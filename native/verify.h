// Checks native/flat.h against Tree-sitter's own cursors, for use after updating the vendored
// copy: flat.h reads its private structures. Build with -DBP_VERIFY in package.blood's `c_flags`;
// each parse is then done both ways. When bp exits, it prints how many trees differed to stderr,
// and exits with status 1 if any did.

#include <stdatomic.h>
#include <unistd.h>

static bool words_push(Words *w, uint32_t value) {
    if (w->len == w->cap) {
        size_t cap = w->cap ? w->cap * 2 : 256;
        uint32_t *grown = realloc(w->items, cap * sizeof(uint32_t));
        if (!grown) return false;
        w->items = grown;
        w->cap = cap;
    }
    w->items[w->len++] = value;
    return true;
}

static void doc_free(BpDoc *doc) {
    if (!doc) return;
    free(doc->columns);
    free(doc->matches.items);
    free(doc);
}

typedef struct {
    const void **ids;
    uint32_t *indexes;
    size_t mask;
} IdMap;

static size_t id_slot(const IdMap *map, const void *id) {
    uint64_t h = (uint64_t)(uintptr_t)id * UINT64_C(0x9e3779b97f4a7c15);
    size_t slot = (size_t)(h >> 20) & map->mask;
    while (map->ids[slot] && map->ids[slot] != id) slot = (slot + 1) & map->mask;
    return slot;
}

static bool old_flatten(BpDoc *doc, const TSTree *tree, const TSLanguage *language, IdMap *map) {
    TSNode root = ts_tree_root_node(tree);
    size_t capacity = ts_node_descendant_count(root);
    if (capacity == 0) capacity = 1;
    doc->columns = malloc(capacity * COLUMNS * sizeof(uint32_t));
    size_t slots = 64;
    while (slots < capacity * 2) slots *= 2;
    map->ids = calloc(slots, sizeof(void *));
    map->indexes = malloc(slots * sizeof(uint32_t));
    map->mask = slots - 1;
    if (!doc->columns || !map->ids || !map->indexes) return false;
    doc->capacity = capacity;
    uint32_t *col[COLUMNS];
    for (int c = 0; c < COLUMNS; c++) col[c] = doc->columns + (size_t)c * capacity;

    TSFieldId operator_field = ts_language_field_id_for_name(language, "operator", 8);
    TSTreeCursor cursor = ts_tree_cursor_new(root);
    // The root has no parent: NO_NODE in src/ts.blood.
    uint32_t parent = UINT32_MAX;
    bool ok = true;
    for (;;) {
        TSNode node = ts_tree_cursor_current_node(&cursor);
        uint32_t i = (uint32_t)doc->count;
        if (i >= capacity) {
            ok = false;
            break;
        }
        doc->count++;
        TSPoint start = ts_node_start_point(node);
        TSPoint end = ts_node_end_point(node);
        uint32_t kind = ts_node_symbol(node);
        if (ts_node_is_named(node)) kind |= FLAG_NAMED;
        if (ts_node_is_extra(node)) kind |= FLAG_EXTRA;
        if (ts_node_is_missing(node)) kind |= FLAG_MISSING;
        if (operator_field && ts_tree_cursor_current_field_id(&cursor) == operator_field)
            kind |= FLAG_OPERATOR;
        col[COL_START][i] = ts_node_start_byte(node);
        col[COL_END][i] = ts_node_end_byte(node);
        col[COL_START_ROW][i] = start.row;
        col[COL_START_COL][i] = start.column;
        col[COL_END_ROW][i] = end.row;
        col[COL_END_COL][i] = end.column;
        col[COL_PARENT][i] = parent;
        col[COL_KIND][i] = kind;
        size_t slot = id_slot(map, node.id);
        if (!map->ids[slot]) {
            map->ids[slot] = node.id;
            map->indexes[slot] = i;
        }
        if (ts_tree_cursor_goto_first_child(&cursor)) {
            parent = i;
            continue;
        }
        col[COL_NEXT][i] = i + 1;
        bool done = false;
        uint32_t at = i;
        while (!ts_tree_cursor_goto_next_sibling(&cursor)) {
            if (!ts_tree_cursor_goto_parent(&cursor)) {
                done = true;
                break;
            }
            at = col[COL_PARENT][at];
            col[COL_NEXT][at] = (uint32_t)doc->count;
        }
        if (done) break;
        parent = col[COL_PARENT][at];
    }
    ts_tree_cursor_delete(&cursor);
    return ok;
}

static bool old_collect(BpDoc *doc, const TSTree *tree, const TSQuery *query,
                            const IdMap *map) {
    static _Thread_local TSQueryCursor *cursor = NULL;
    if (!cursor) cursor = ts_query_cursor_new();
    if (!cursor) return false;
    ts_query_cursor_exec(cursor, query, ts_tree_root_node(tree));
    TSQueryMatch match;
    while (ts_query_cursor_next_match(cursor, &match)) {
        if (!words_push(&doc->matches, match.pattern_index)) return false;
        if (!words_push(&doc->matches, match.capture_count)) return false;
        for (uint16_t c = 0; c < match.capture_count; c++) {
            size_t slot = id_slot(map, match.captures[c].node.id);
            uint32_t node = map->ids[slot] ? map->indexes[slot] : UINT32_MAX;
            if (!words_push(&doc->matches, match.captures[c].index)) return false;
            if (!words_push(&doc->matches, node)) return false;
        }
    }
    return true;
}

static _Atomic int verified, differing;

__attribute__((destructor)) static void verify_print(void) {
    fprintf(stderr, "verify: %d trees the same, %d different\n", verified - differing, differing);
    if (differing) _exit(1);
}

static bool verify_columns(const BpDoc *a, const BpDoc *b) {
    if (a->count != b->count) return false;
    for (size_t c = 0; c < COLUMNS; c++) {
        if (memcmp(a->columns + c * a->capacity, b->columns + c * b->capacity, a->count * sizeof(uint32_t))) return false;
    }
    return true;
}

static void verify(const BpDoc *doc, const TSTree *tree, const TSLanguage *language, const BpQuery *q) {
    BpDoc *old = calloc(1, sizeof(BpDoc));
    IdMap map = {0};
    if (!old || !old_flatten(old, tree, language, &map) || (q && !old_collect(old, tree, q->query, &map))) abort();
    size_t words = old->matches.len;
    bool tree_same = verify_columns(old, doc);
    bool same = tree_same && words == doc->matches.len &&
                (words == 0 || !memcmp(old->matches.items, doc->matches.items, words * sizeof(uint32_t)));
    verified++;
    if (!same && ++differing <= 20) {
        fprintf(stderr, "verify: %s: %s differ; %zu nodes, %zu and %zu match words\n",
                language->name ? language->name : "?", tree_same ? "matches" : "nodes", old->count, words, doc->matches.len);
    }
    free(map.ids);
    free(map.indexes);
    doc_free(old);
}
