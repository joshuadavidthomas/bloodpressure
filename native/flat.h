// Flattening and query matching over the flat columns. Included by bp_ts.c after "lib.c", because
// both read Tree-sitter's own structures: subtrees, and a compiled query's steps.

// ---- Per-thread buffers ----

typedef struct {
    const Subtree *children;
    const TSSymbol *aliases;
    const TSFieldMapEntry *fields, *fields_end;
    Length position;     // where the next child starts, its padding excluded
    uint32_t count, at;  // children, and the next one
    uint32_t structural; // the next child's index without extras
    uint32_t node;       // the visible node these are children of
    uint32_t supertypes; // for a hidden node: its and its hidden ancestors' supertypes
    uint16_t field;      // for a hidden node: its field
    uint16_t cursor_field;
    bool later_field; // whether a later sibling can have `field`
    bool hidden, extra; // whether the node is hidden, and an extra
} Frame;

typedef struct { TSSymbol symbol; uint32_t up; } Supertype;

typedef struct {
    uint32_t *items; // (capture, node) pairs
    uint32_t len, cap;
} Captures;

typedef struct {
    Frame *frames;
    size_t frames_cap;
    // Per node, for the matcher:
    uint16_t *field;            // the field id, with LATER_FIELD
    uint32_t *depth;
    uint32_t *supertype;        // index + 1 in `supertypes`
    const Subtree **subtree;
    size_t nodes_cap;
    Supertype *supertypes;
    size_t supertypes_len, supertypes_cap;
    // Matching:
    QueryStateList states;
    Captures *lists;
    uint32_t lists_len, lists_cap;
    uint32_t *free_lists;
    uint32_t free_len;
} Scratch;

// `ts_tree_cursor_parent_node` gives an error node, though it is an extra, the alias its place would
// have, so the matcher does not see that its children are in an error.
enum { LATER_FIELD = 0x8000, ALIASED_ERROR = 0x4000, FIELD_ID = 0x3fff };

static bool grow(void *buffer, size_t *cap, size_t want, size_t item) {
    if (want <= *cap) return true;
    size_t next = *cap ? *cap : 64;
    while (next < want) next *= 2;
    void *grown = realloc(*(void **)buffer, next * item);
    if (!grown) return false;
    *(void **)buffer = grown;
    *cap = next;
    return true;
}

static bool scratch_nodes(Scratch *s, size_t nodes) {
    if (nodes <= s->nodes_cap) return true;
    size_t cap = nodes + nodes / 2;
    free(s->field); free(s->depth); free(s->supertype); free(s->subtree);
    s->field = malloc(cap * sizeof *s->field);
    s->depth = malloc(cap * sizeof *s->depth);
    s->supertype = malloc(cap * sizeof *s->supertype);
    s->subtree = malloc(cap * sizeof *s->subtree);
    s->nodes_cap = s->field && s->depth && s->supertype && s->subtree ? cap : 0;
    return s->nodes_cap != 0;
}

// ---- Queries ----

typedef struct {
    TSQuery *query;
    uint16_t first[65536]; // by kind id: one past the pattern map's first entry for that root
    bool any_supertype, any_negated;
} BpQuery;

static BpQuery *query_prepare(TSQuery *query) {
    BpQuery *q = calloc(1, sizeof(BpQuery));
    if (!q) { ts_query_delete(query); return NULL; }
    q->query = query;
    for (uint32_t i = query->pattern_map.size; i-- > query->wildcard_root_pattern_count;) {
        TSSymbol symbol = query->steps.contents[query->pattern_map.contents[i].step_index].symbol;
        q->first[symbol] = (uint16_t)(i + 1);
    }
    for (uint32_t i = 0; i < query->steps.size; i++) {
        if (query->steps.contents[i].supertype_symbol) q->any_supertype = true;
        if (query->steps.contents[i].negated_field_list_id) q->any_negated = true;
    }
    return q;
}

// ---- Flattening ----

static inline void frame_enter(Frame *f, Subtree parent, const TSLanguage *language, Length position) {
    f->children = ts_subtree_children(parent);
    f->count = parent.ptr->child_count;
    f->at = 0;
    f->structural = 0;
    f->position = position;
    f->aliases = ts_language_alias_sequence(language, parent.ptr->production_id);
    ts_language_field_map(language, parent.ptr->production_id, &f->fields, &f->fields_end);
}

// Whether a child after `structural` can have the field.
static bool field_after(const Frame *f, TSFieldId field, uint32_t structural) {
    for (const TSFieldMapEntry *m = f->fields; m < f->fields_end; m++) {
        if (m->field_id == field && m->child_index > structural) return true;
    }
    return false;
}

// The same preorder walk as `TSTreeCursor`'s, without going back over a node's siblings and
// ancestors for each fact about it.
static bool flatten(BpDoc *doc, const TSTree *tree, const TSLanguage *language, const BpQuery *q, Scratch *s) {
    size_t capacity = (size_t)ts_subtree_visible_descendant_count(tree->root) + 1;
    if (!scratch_nodes(s, capacity) || !grow(&s->frames, &s->frames_cap, 1, sizeof(Frame))) return false;
    if (capacity > doc->capacity) {
        size_t cap = capacity + capacity / 2;
        free(doc->columns);
        doc->columns = malloc(cap * COLUMNS * sizeof(uint32_t));
        doc->capacity = doc->columns ? cap : 0;
        if (!doc->columns) return false;
    }
    uint32_t *col[COLUMNS];
    for (int c = 0; c < COLUMNS; c++) col[c] = doc->columns + (size_t)c * doc->capacity;
    const bool keep_subtrees = q && q->any_negated, keep_supertypes = q && q->any_supertype;
    const TSSymbolMetadata *metadata = language->symbol_metadata;
    const TSSymbol *public_symbols = language->public_symbol_map;
    TSFieldId operator_field = ts_language_field_id_for_name(language, "operator", 8);
    s->supertypes_len = 0;

    uint32_t count = 0;
    size_t top = 0; // frames in use
    uint32_t depth = 0;
    const Subtree *slot = &tree->root;
    Subtree node = tree->root;
    Length position = ts_subtree_padding(node);
    TSSymbol alias = 0;
    uint32_t parent = UINT32_MAX, supertype = 0;
    uint16_t field = 0, cursor_field = 0;
    bool later_field = false, aliased_extra = false;
    for (;;) {
        // `node` is visible.
        uint32_t i = count++;
        if (i >= capacity) return false;
        Length size = ts_subtree_size(node);
        TSPoint end = point_add(position.extent, size.extent);
        TSSymbol symbol = alias ? alias : ts_subtree_symbol(node);
        bool named = alias ? metadata[alias].named : ts_subtree_named(node);
        uint32_t kind = symbol == ts_builtin_sym_error ? symbol : public_symbols[symbol];
        if (named) kind |= FLAG_NAMED;
        if (ts_subtree_extra(node)) kind |= FLAG_EXTRA;
        if (ts_subtree_missing(node)) kind |= FLAG_MISSING;
        if (operator_field && cursor_field == operator_field) kind |= FLAG_OPERATOR;
        col[COL_START][i] = position.bytes;
        col[COL_END][i] = position.bytes + size.bytes;
        col[COL_START_ROW][i] = position.extent.row;
        col[COL_START_COL][i] = position.extent.column;
        col[COL_END_ROW][i] = end.row;
        col[COL_END_COL][i] = end.column;
        col[COL_PARENT][i] = parent;
        col[COL_KIND][i] = kind;
        s->field[i] = (uint16_t)(field | (later_field ? LATER_FIELD : 0) | (aliased_extra ? ALIASED_ERROR : 0));
        s->depth[i] = depth;
        if (keep_subtrees) s->subtree[i] = slot;
        if (keep_supertypes) s->supertype[i] = supertype;

        Frame *f;
        if (ts_subtree_visible_child_count(node) > 0) {
            if (!grow(&s->frames, &s->frames_cap, top + 1, sizeof(Frame))) return false;
            f = &s->frames[top++];
            frame_enter(f, node, language, position);
            f->node = i;
            f->hidden = false;
            f->field = f->cursor_field = 0;
            f->later_field = false;
            f->supertypes = 0;
            depth++;
        } else {
            col[COL_NEXT][i] = i + 1;
            if (top == 0) break;
            f = &s->frames[top - 1];
        }

        // Find the next visible node.
        for (;;) {
            if (f->at == f->count) {
                if (!f->hidden) {
                    col[COL_NEXT][f->node] = count;
                    depth--;
                }
                if (--top == 0) goto done;
                f--;
                continue;
            }
            slot = &f->children[f->at];
            node = *slot;
            if (f->at++ > 0) f->position = length_add(f->position, ts_subtree_padding(node));
            position = f->position;
            f->position = length_add(position, ts_subtree_size(node));
            bool extra = ts_subtree_extra(node);
            uint32_t structural = f->structural;
            alias = 0;
            aliased_extra = false;
            if (!extra) {
                if (f->aliases) alias = f->aliases[structural];
                f->structural++;
            } else if (f->aliases && ts_subtree_is_error(node)) {
                aliased_extra = f->aliases[structural] != 0;
            }
            bool visible = alias || ts_subtree_visible(node);
            if (!visible && ts_subtree_visible_child_count(node) == 0) continue;

            // Its field is the one its parent's production gives it, or its hidden parent's.
            field = f->field;
            later_field = f->later_field;
            cursor_field = f->cursor_field;
            if (extra) {
                cursor_field = 0;
            } else if (f->fields != f->fields_end) {
                TSFieldId own = 0;
                for (const TSFieldMapEntry *m = f->fields; m < f->fields_end; m++) {
                    if (!m->inherited && m->child_index == structural) { own = m->field_id; break; }
                }
                if (own) {
                    field = cursor_field = own;
                    later_field = field_after(f, own, structural);
                    for (const Frame *h = f; h->hidden && !later_field; h--) {
                        if (!h->extra) later_field = field_after(h - 1, own, h[-1].structural - 1);
                    }
                }
            }
            supertype = f->supertypes;
            if (keep_supertypes) {
                TSSymbol own = alias ? alias : ts_subtree_symbol(node);
                if (own < ts_builtin_sym_error_repeat && metadata[own].supertype) {
                    if (!grow(&s->supertypes, &s->supertypes_cap, s->supertypes_len + 1, sizeof(Supertype))) return false;
                    s->supertypes[s->supertypes_len++] = (Supertype){own, supertype};
                    supertype = (uint32_t)s->supertypes_len;
                }
            }
            if (visible) {
                parent = f->node;
                break;
            }
            if (!grow(&s->frames, &s->frames_cap, top + 1, sizeof(Frame))) return false;
            uint32_t owner = s->frames[top - 1].node;
            f = &s->frames[top++];
            frame_enter(f, node, language, position);
            f->node = owner;
            f->hidden = true;
            f->extra = extra;
            f->field = field;
            f->cursor_field = cursor_field;
            f->later_field = later_field;
            f->supertypes = supertype;
        }
    }
done:
    doc->count = count;
    return true;
}

// ---- Matching ----

// Runs a compiled query the way `ts_query_cursor__advance` does over a whole tree with no ranges
// or limits, but reads nodes from the columns, and does nothing at a node that starts no pattern
// and that no match in progress waits for.

typedef struct {
    BpDoc *doc;
    const TSTree *tree;
    const TSQuery *query;
    const BpQuery *q;
    Scratch *s;
    const uint32_t *start, *end, *next, *parent, *kind;
    bool failed;
} Matcher;

static uint32_t list_new(Matcher *m) {
    Scratch *s = m->s;
    if (s->free_len > 0) {
        uint32_t id = s->free_lists[--s->free_len];
        s->lists[id].len = 0;
        return id;
    }
    if (s->lists_len == s->lists_cap) {
        uint32_t cap = s->lists_cap ? s->lists_cap * 2 : 32;
        Captures *lists = realloc(s->lists, cap * sizeof(Captures));
        if (lists) s->lists = lists;
        uint32_t *free_lists = realloc(s->free_lists, cap * sizeof(uint32_t));
        if (free_lists) s->free_lists = free_lists;
        if (!lists || !free_lists) { m->failed = true; return CAPTURE_LIST_NONE; }
        s->lists_cap = cap;
    }
    s->lists[s->lists_len] = (Captures){0};
    return s->lists_len++;
}

static void list_free(Scratch *s, uint32_t id) {
    if (id != CAPTURE_LIST_NONE) s->free_lists[s->free_len++] = id;
}

static inline uint32_t list_len(const Scratch *s, uint32_t id) { return id == CAPTURE_LIST_NONE ? 0 : s->lists[id].len; }

static void list_push(Matcher *m, uint32_t id, const uint32_t *words, uint32_t count) {
    if (id == CAPTURE_LIST_NONE) return;
    Captures *list = &m->s->lists[id];
    if (list->len + count > list->cap) {
        uint32_t cap = list->cap ? list->cap : 16;
        while (cap < list->len + count) cap *= 2;
        uint32_t *items = realloc(list->items, cap * sizeof(uint32_t));
        if (!items) { m->failed = true; return; }
        list->items = items;
        list->cap = cap;
    }
    if (count) memcpy(list->items + list->len, words, count * sizeof(uint32_t));
    list->len += count;
}

static void state_capture(Matcher *m, QueryState *state, const QueryStep *step, uint32_t node) {
    if (state->capture_list_id == CAPTURE_LIST_NONE) state->capture_list_id = list_new(m);
    for (unsigned j = 0; j < MAX_STEP_CAPTURE_COUNT && step->capture_ids[j] != NONE; j++) {
        list_push(m, state->capture_list_id, (uint32_t[2]){step->capture_ids[j], node}, 2);
    }
}

static QueryState *state_copy(Matcher *m, uint32_t at) {
    QueryState copy = m->s->states.contents[at];
    if (copy.capture_list_id != CAPTURE_LIST_NONE) {
        uint32_t id = list_new(m);
        if (id != CAPTURE_LIST_NONE) {
            Captures old = m->s->lists[copy.capture_list_id];
            list_push(m, id, old.items, old.len);
        }
        copy.capture_list_id = id;
    }
    array_insert(&m->s->states, at + 1, copy);
    return &m->s->states.contents[at + 1];
}

static void state_finish(Matcher *m, const QueryState *state) {
    Words *out = &m->doc->matches;
    // `TSQueryMatch.capture_count` has 16 bits, so a longer match loses its count's high ones.
    uint32_t words = 2 * (uint32_t)(uint16_t)(list_len(m->s, state->capture_list_id) / 2);
    if (out->len + words + 2 > out->cap) {
        size_t cap = out->cap ? out->cap : 1024;
        while (cap < out->len + words + 2) cap *= 2;
        uint32_t *items = realloc(out->items, cap * sizeof(uint32_t));
        if (!items) { m->failed = true; return; }
        out->items = items;
        out->cap = cap;
    }
    uint32_t *at = out->items + out->len;
    at[0] = state->pattern_index;
    at[1] = words / 2;
    if (words) memcpy(at + 2, m->s->lists[state->capture_list_id].items, words * sizeof(uint32_t));
    out->len += words + 2;
    list_free(m->s, state->capture_list_id);
}

static bool later_sibling(const Matcher *m, uint32_t node) {
    uint32_t parent = m->parent[node];
    return parent != UINT32_MAX && m->next[node] < m->next[parent];
}

static bool later_named_sibling(const Matcher *m, uint32_t node) {
    uint32_t parent = m->parent[node];
    if (parent == UINT32_MAX) return false;
    uint32_t end = m->next[parent];
    for (uint32_t at = m->next[node]; at < end; at = m->next[at]) if (m->kind[at] & FLAG_NAMED) return true;
    return false;
}

static bool has_field(const Matcher *m, uint32_t node, TSFieldId field) {
    TSNode n = {{m->start[node], 0, 0, 0}, m->s->subtree[node], m->tree};
    return ts_node_child_by_field_id(n, field).id != NULL;
}

static bool has_supertype(const Matcher *m, uint32_t node, TSSymbol symbol) {
    uint32_t at = m->s->supertype[node];
    for (unsigned i = 0; i < 8 && at; i++) {
        const Supertype *s = &m->s->supertypes[at - 1];
        if (s->symbol == symbol) return true;
        at = s->up;
    }
    return false;
}

static void state_start(Matcher *m, const PatternEntry *pattern, uint32_t depth) {
    const QueryStep *step = &m->query->steps.contents[pattern->step_index];
    uint32_t start_depth = depth - step->depth;
    QueryStateList *states = &m->s->states;
    uint32_t index = states->size;
    while (index > 0) {
        const QueryState *prev = &states->contents[index - 1];
        if (prev->start_depth < start_depth) break;
        if (prev->start_depth == start_depth) {
            if (prev->pattern_index == pattern->pattern_index && prev->step_index == pattern->step_index) return;
            if (prev->pattern_index <= pattern->pattern_index) break;
        }
        index--;
    }
    array_insert(states, index, ((QueryState){
        .id = UINT32_MAX,
        .capture_list_id = CAPTURE_LIST_NONE,
        .heap_insert_order = UINT32_MAX,
        .step_index = pattern->step_index,
        .pattern_index = pattern->pattern_index,
        .start_depth = start_depth,
        .seeking_immediate_match = true,
        .needs_parent = step->depth == 1,
    }));
}

static bool state_precedes(const Matcher *m, const QueryState *a, const QueryState *b) {
    if (a->start_depth != b->start_depth) return a->start_depth < b->start_depth;
    if (a->pattern_index != b->pattern_index) return a->pattern_index < b->pattern_index;
    uint32_t a_len = list_len(m->s, a->capture_list_id), b_len = list_len(m->s, b->capture_list_id);
    if ((a_len == 0) != (b_len == 0)) return a_len == 0;
    if (a_len == 0) return false;
    return m->start[m->s->lists[a->capture_list_id].items[1]] < m->start[m->s->lists[b->capture_list_id].items[1]];
}

static void compare_captures(const Matcher *m, const QueryState *left, const QueryState *right, bool *left_has, bool *right_has) {
    uint32_t ln = list_len(m->s, left->capture_list_id), rn = list_len(m->s, right->capture_list_id);
    const uint32_t *l = ln ? m->s->lists[left->capture_list_id].items : NULL;
    const uint32_t *r = rn ? m->s->lists[right->capture_list_id].items : NULL;
    *left_has = *right_has = true;
    uint32_t i = 0, j = 0;
    while (i < ln && j < rn) {
        uint32_t a = l[i + 1], b = r[j + 1];
        if (a == b && l[i] == r[j]) { i += 2; j += 2; continue; }
        int order = 0;
        if (a != b) {
            if (m->start[a] != m->start[b]) order = m->start[a] < m->start[b] ? -1 : 1;
            else if (m->end[a] != m->end[b]) order = m->end[a] > m->end[b] ? -1 : 1;
        }
        if (order <= 0) { *right_has = false; i += 2; }
        if (order >= 0) { *left_has = false; j += 2; }
    }
    if (i < ln) *right_has = false;
    if (j < rn) *left_has = false;
}

// Moves the states that wait for a node at this depth. Returns whether any changed.
static bool states_advance(Matcher *m, uint32_t node, uint32_t depth) {
    QueryStateList *states = &m->s->states;
    const QueryStep *steps = m->query->steps.contents;
    const uint32_t kind = m->kind[node];
    const TSSymbol symbol = (TSSymbol)(kind & 0xffff);
    const bool named = kind & FLAG_NAMED, missing = kind & FLAG_MISSING;
    const TSFieldId field = m->s->field[node] & FIELD_ID;
    bool changed = false;
    for (uint32_t j = 0, copies = 0; j < states->size; j += 1 + copies) {
        QueryState *state = &states->contents[j];
        const QueryStep *step = &steps[state->step_index];
        copies = 0;
        if ((uint32_t)state->start_depth + (uint32_t)step->depth != depth) continue;

        bool matches;
        if (step->symbol == WILDCARD_SYMBOL) {
            matches = step->is_missing ? missing : symbol != ts_builtin_sym_error && (named || !step->is_named);
        } else {
            matches = symbol == step->symbol && (!step->is_missing || missing);
        }
        bool later = later_sibling(m, node);
        if ((step->is_immediate && named && !state->skipped_quantifier) || state->seeking_immediate_match) later = false;
        if (matches && step->is_last_child && later_named_sibling(m, node)) matches = false;
        if (matches && step->supertype_symbol && !has_supertype(m, node, step->supertype_symbol)) matches = false;
        if (step->field) {
            if (step->field != field) matches = false;
            else if (!(m->s->field[node] & LATER_FIELD)) later = false;
        }
        if (matches && step->negated_field_list_id) {
            const TSFieldId *absent = &m->query->negated_fields.contents[step->negated_field_list_id];
            for (; *absent; absent++) if (has_field(m, node, *absent)) { matches = false; break; }
        }

        if (!matches) {
            if (!later) {
                list_free(m->s, state->capture_list_id);
                array_erase(states, j);
                j--;
                changed = true;
            }
            continue;
        }
        changed = true;

        if (later && (step->contains_captures || ts_query__step_is_fallible(m->query, state->step_index))) {
            state_copy(m, j);
            state = &states->contents[j];
            copies++;
        }

        if (state->needs_parent) {
            uint32_t parent = m->parent[node];
            if (parent == UINT32_MAX) {
                list_free(m->s, state->capture_list_id);
                array_erase(states, j);
                j--;
                continue;
            }
            state->needs_parent = false;
            const QueryStep *root = step;
            do root--; while (root->is_dead_end || root->is_pass_through || root->depth > 0);
            if (root->capture_ids[0] != NONE) state_capture(m, state, root, parent);
        }
        if (step->capture_ids[0] != NONE) state_capture(m, state, step, node);

        state->step_index++;
        const QueryStep *next = &steps[state->step_index];
        state->seeking_immediate_match = step->symbol == WILDCARD_SYMBOL && !step->is_named && next->is_immediate;
        state->skipped_quantifier = false;

        uint32_t end = j + 1;
        for (uint32_t k = j; k < end; k++) {
            QueryState *child = &states->contents[k];
            const QueryStep *at = &steps[child->step_index];
            if (at->alternative_index == NONE) continue;
            if (at->is_dead_end) {
                child->step_index = at->alternative_index;
                k--;
                continue;
            }
            uint32_t child_at = k;
            if (at->is_pass_through) {
                child->step_index++;
                k--;
            }
            if (at->alternative_is_skip && at->is_last_child && later_named_sibling(m, node)) continue;
            uint16_t child_step = child->step_index;
            QueryState *copy = state_copy(m, child_at);
            end++;
            copies++;
            copy->step_index = at->alternative_index;
            if (at->is_pass_through) copy->seeking_immediate_match = true;
            if (at->alternative_is_skip) {
                if (!at->is_immediate) {
                    copy->skipped_quantifier = steps[at->alternative_index].depth == at->depth;
                } else if (steps[child_step - 1].depth < at->depth) {
                    copy->seeking_immediate_match = true;
                }
            }
        }
    }
    return changed;
}

// Drops states whose captures another state of the same pattern holds, and reports those that are
// done. Returns whether the list changed.
static bool states_settle(Matcher *m) {
    QueryStateList *states = &m->s->states;
    const QueryStep *steps = m->query->steps.contents;
    bool changed = false;
    for (uint32_t i = 1; i < states->size; i++) {
        if (!state_precedes(m, &states->contents[i], &states->contents[i - 1])) continue;
        QueryState key = states->contents[i];
        uint32_t j = i;
        do {
            states->contents[j] = states->contents[j - 1];
            j--;
        } while (j > 0 && state_precedes(m, &key, &states->contents[j - 1]));
        states->contents[j] = key;
    }
    for (uint32_t j = 0; j < states->size; j++) states->contents[j].has_in_progress_alternatives = false;
    for (uint32_t j = 0; j < states->size; j++) {
        QueryState *state = &states->contents[j];
        bool removed = false;
        for (uint32_t k = j + 1; k < states->size; k++) {
            QueryState *other = &states->contents[k];
            if (other->start_depth != state->start_depth || other->pattern_index != state->pattern_index) break;
            uint32_t a = list_len(m->s, state->capture_list_id), b = list_len(m->s, other->capture_list_id);
            if (a && b && m->start[m->s->lists[other->capture_list_id].items[1]] >= m->end[m->s->lists[state->capture_list_id].items[a - 1]]) break;
            bool left_has, right_has;
            compare_captures(m, state, other, &left_has, &right_has);
            if (left_has) {
                if (state->step_index == other->step_index && (other->seeking_immediate_match || !state->seeking_immediate_match)) {
                    list_free(m->s, other->capture_list_id);
                    array_erase(states, k);
                    k--;
                    changed = true;
                    continue;
                }
                other->has_in_progress_alternatives = true;
            }
            if (right_has) {
                if (state->step_index == other->step_index && (state->seeking_immediate_match || !other->seeking_immediate_match)) {
                    list_free(m->s, state->capture_list_id);
                    array_erase(states, j);
                    j--;
                    removed = changed = true;
                    break;
                }
                state->has_in_progress_alternatives = true;
            }
        }
        if (!removed && steps[state->step_index].depth == PATTERN_DONE_MARKER && !state->has_in_progress_alternatives) {
            state_finish(m, state);
            array_erase(states, j);
            j--;
            changed = true;
        }
    }
    return changed;
}

// Leaves the nodes at depths `from` down to `to`: drops the states that needed something inside
// them, and reports the done ones that were waiting for a longer match there.
static bool states_leave(Matcher *m, uint32_t from, uint32_t to) {
    QueryStateList *states = &m->s->states;
    const QueryStep *steps = m->query->steps.contents;
    bool any = false;
    for (uint32_t i = 0; i < states->size && !any; i++) {
        const QueryState *state = &states->contents[i];
        uint16_t depth = steps[state->step_index].depth;
        any = depth == PATTERN_DONE_MARKER ? state->start_depth > to || to == 0
                                           : (uint32_t)state->start_depth + depth > to;
    }
    if (!any) return false;
    for (uint32_t at = from + 1; at-- > to;) {
        uint32_t kept = 0;
        for (uint32_t i = 0; i < states->size; i++) {
            const QueryState *state = &states->contents[i];
            uint16_t depth = steps[state->step_index].depth;
            if (depth == PATTERN_DONE_MARKER && (state->start_depth > at || at == 0)) {
                state_finish(m, state);
            } else if (depth != PATTERN_DONE_MARKER && (uint32_t)state->start_depth + depth > at) {
                list_free(m->s, state->capture_list_id);
            } else {
                states->contents[kept++] = *state;
            }
        }
        states->size = kept;
    }
    return true;
}

static bool collect_matches(BpDoc *doc, const TSTree *tree, const BpQuery *q, Scratch *s) {
    size_t cap = doc->capacity;
    Matcher m = {
        .doc = doc, .tree = tree, .query = q->query, .q = q, .s = s,
        .start = doc->columns + COL_START * cap, .end = doc->columns + COL_END * cap,
        .next = doc->columns + COL_NEXT * cap, .parent = doc->columns + COL_PARENT * cap,
        .kind = doc->columns + COL_KIND * cap,
    };
    const TSQuery *query = q->query;
    const QueryStep *steps = query->steps.contents;
    const PatternEntry *map = query->pattern_map.contents;
    const uint32_t wildcards = query->wildcard_root_pattern_count, map_len = query->pattern_map.size;
    const uint32_t nodes = (uint32_t)doc->count;
    array_clear(&s->states);
    s->free_len = 0;
    for (uint32_t i = 0; i < s->lists_len; i++) s->free_lists[s->free_len++] = i;
    bool dirty = false; // whether the states changed since `states_settle` last left them alone
    for (uint32_t i = 0; i < nodes; i++) {
        TSSymbol symbol = (TSSymbol)(m.kind[i] & 0xffff);
        uint32_t first = q->first[symbol];
        if (!first && !wildcards && s->states.size == 0) continue;
        uint32_t depth = s->depth[i];
        TSFieldId field = s->field[i] & FIELD_ID;
        uint32_t parent = m.parent[i];
        bool in_error = parent != UINT32_MAX && (m.kind[parent] & 0xffff) == ts_builtin_sym_error && !(s->field[parent] & ALIASED_ERROR);
        if (symbol != ts_builtin_sym_error) {
            for (uint32_t w = 0; w < wildcards; w++) {
                const QueryStep *step = &steps[map[w].step_index];
                if ((map[w].is_rooted || !in_error) && (!step->field || step->field == field) &&
                    (!step->supertype_symbol || s->supertype[i])) {
                    state_start(&m, &map[w], depth);
                    dirty = true;
                }
            }
        }
        if (first) {
            for (uint32_t p = first - 1; p < map_len; p++) {
                const QueryStep *step = &steps[map[p].step_index];
                if (step->symbol != symbol) break;
                if ((map[p].is_rooted || !in_error) && (!step->field || step->field == field)) {
                    state_start(&m, &map[p], depth);
                    dirty = true;
                }
            }
        }
        if (s->states.size > 0) {
            if (states_advance(&m, i, depth)) dirty = true;
            if (dirty) dirty = states_settle(&m);
            uint32_t to = i + 1 < nodes ? s->depth[i + 1] : 0;
            if (to <= depth && states_leave(&m, depth, to)) dirty = true;
        }
        if (m.failed) return false;
    }
    return !m.failed;
}
