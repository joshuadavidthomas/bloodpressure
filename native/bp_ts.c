// The C side of bloodpressure's Tree-sitter binding (`src/ts.blood`).
//
// It loads grammars, compiles queries, and parses. A parsed tree is flattened into preorder
// arrays, one column per node property, so Blood never walks a `TSNode`: a node is its preorder
// index, its first child is the next index, and its next sibling is where its subtree ends.

#include <dlfcn.h>
#include <mimalloc.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lib.c" // Tree-sitter, whole: flat.h reads its trees and queries

enum { COLUMNS = 9 };
enum { COL_START, COL_END, COL_START_ROW, COL_START_COL, COL_END_ROW, COL_END_COL, COL_NEXT, COL_PARENT, COL_KIND };
enum { FLAG_NAMED = 1u << 16, FLAG_EXTRA = 1u << 17, FLAG_MISSING = 1u << 18, FLAG_OPERATOR = 1u << 19 };

typedef struct {
    uint32_t *items;
    size_t len;
    size_t cap;
} Words;

typedef struct {
    uint32_t *columns; // COLUMNS runs of `capacity` words
    size_t capacity;
    size_t count;
    Words matches; // per match: pattern, capture count, then (capture, node) pairs
} BpDoc;

static uint32_t copy_text(const char *text, size_t len, uint8_t *out, size_t cap) {
    size_t n = len < cap ? len : cap;
    if (n) memcpy(out, text, n);
    return (uint32_t)len;
}

static char *c_string(const uint8_t *text, size_t len) {
    char *copy = malloc(len + 1);
    if (!copy) return NULL;
    if (len) memcpy(copy, text, len);
    copy[len] = 0;
    return copy;
}

// ---- Memory ----

// Tree-sitter allocates every tree and stack node on its own, from every core at once. It never
// checks for NULL, so running out of memory ends the process here.

static void *must(void *memory, size_t size) {
    if (memory || size == 0) return memory;
    fprintf(stderr, "bp: tree-sitter failed to allocate %zu bytes\n", size);
    abort();
}

static void *ts_alloc(size_t size) { return must(mi_malloc(size), size); }
static void *ts_alloc_zeroed(size_t count, size_t size) { return must(mi_calloc(count, size), count * size); }
static void *ts_resize(void *memory, size_t size) { return must(mi_realloc(memory, size), size); }

// Runs before `main`, so no block ever comes from one allocator and goes back to the other.
__attribute__((constructor)) static void use_mimalloc(void) {
    ts_set_allocator(ts_alloc, ts_alloc_zeroed, ts_resize, mi_free);
}

// ---- Grammars ----

// Returns the `TSLanguage *`, or 0 with status[0] = 1 (library) or 2 (symbol) and the loader's
// message in `err`, whose full length is status[1]. The library stays open for good: languages and
// queries point into it.
uint64_t bp_ts_grammar_open(const uint8_t *path, size_t path_len, const uint8_t *symbol,
                            size_t symbol_len, uint8_t *err, size_t err_cap, uint32_t *status,
                            size_t status_len) {
    if (status_len < 2) return 0;
    status[0] = 0;
    status[1] = 0;
    char *cpath = c_string(path, path_len);
    char *csymbol = c_string(symbol, symbol_len);
    uint64_t language = 0;
    if (cpath && csymbol) {
        void *library = dlopen(cpath, RTLD_LAZY | RTLD_LOCAL);
        const char *message = NULL;
        if (!library) {
            message = dlerror();
            status[0] = 1;
        } else {
            dlerror();
            void *address = dlsym(library, csymbol);
            message = dlerror();
            if (message || !address) {
                status[0] = 2;
            } else {
                const TSLanguage *(*make)(void);
                memcpy(&make, &address, sizeof(make));
                language = (uint64_t)(uintptr_t)make();
            }
        }
        if (status[0]) {
            if (!message) message = "the loader gave no reason";
            status[1] = copy_text(message, strlen(message), err, err_cap);
            if (library) dlclose(library);
        }
    } else {
        status[0] = 1;
    }
    free(cpath);
    free(csymbol);
    return language;
}

static const TSLanguage *as_language(uint64_t handle) { return (const TSLanguage *)(uintptr_t)handle; }

static BpDoc *as_doc(uint64_t handle) { return (BpDoc *)(uintptr_t)handle; }

uint32_t bp_ts_abi(uint64_t language) { return ts_language_abi_version(as_language(language)); }
uint32_t bp_ts_abi_min(void) { return TREE_SITTER_MIN_COMPATIBLE_LANGUAGE_VERSION; }
uint32_t bp_ts_abi_max(void) { return TREE_SITTER_LANGUAGE_VERSION; }
uint32_t bp_ts_symbol_count(uint64_t language) { return ts_language_symbol_count(as_language(language)); }

uint32_t bp_ts_symbol_name(uint64_t language, uint32_t symbol, uint8_t *out, size_t cap) {
    const char *name = ts_language_symbol_name(as_language(language), (TSSymbol)symbol);
    return name ? copy_text(name, strlen(name), out, cap) : 0;
}

#include "flat.h"

static TSQuery *as_query(uint64_t handle) { return ((BpQuery *)(uintptr_t)handle)->query; }

// Returns the query, or 0 with its byte offset and `TSQueryError` in `error`.
uint64_t bp_ts_query_new(uint64_t language, const uint8_t *source, size_t len, uint32_t *error,
                         size_t error_len) {
    uint32_t offset = 0;
    TSQueryError kind = TSQueryErrorNone;
    TSQuery *query =
        ts_query_new(as_language(language), (const char *)source, (uint32_t)len, &offset, &kind);
    if (error_len >= 2) {
        error[0] = offset;
        error[1] = (uint32_t)kind;
    }
    return query ? (uint64_t)(uintptr_t)query_prepare(query) : 0;
}

void bp_ts_query_delete(uint64_t query) {
    ts_query_delete(as_query(query));
    free((void *)(uintptr_t)query);
}
uint32_t bp_ts_query_pattern_count(uint64_t query) { return ts_query_pattern_count(as_query(query)); }
uint32_t bp_ts_query_capture_count(uint64_t query) { return ts_query_capture_count(as_query(query)); }
uint32_t bp_ts_query_string_count(uint64_t query) { return ts_query_string_count(as_query(query)); }

uint32_t bp_ts_query_pattern_start(uint64_t query, uint32_t pattern) {
    return ts_query_start_byte_for_pattern(as_query(query), pattern);
}

uint32_t bp_ts_query_capture_name(uint64_t query, uint32_t id, uint8_t *out, size_t cap) {
    uint32_t len = 0;
    const char *name = ts_query_capture_name_for_id(as_query(query), id, &len);
    return copy_text(name, len, out, cap);
}

uint32_t bp_ts_query_string(uint64_t query, uint32_t id, uint8_t *out, size_t cap) {
    uint32_t len = 0;
    const char *text = ts_query_string_value_for_id(as_query(query), id, &len);
    return copy_text(text, len, out, cap);
}

// Writes the pattern's predicate steps as (type, value) pairs and returns how many steps it has.
uint32_t bp_ts_query_predicates(uint64_t query, uint32_t pattern, uint32_t *out, size_t cap) {
    uint32_t count = 0;
    const TSQueryPredicateStep *steps =
        ts_query_predicates_for_pattern(as_query(query), pattern, &count);
    for (uint32_t i = 0; i < count && (size_t)i * 2 + 1 < cap; i++) {
        out[i * 2] = (uint32_t)steps[i].type;
        out[i * 2 + 1] = steps[i].value_id;
    }
    return count;
}

// ---- Parsing ----

#ifdef BP_VERIFY
#include "verify.h"
#endif

// Parses `source`, or only the `range` (start byte, end byte, start row, start column, end row, end
// column) of it when given, and runs `query`. counts receives the node and match-word counts.
// The arrays behind the returned handle last until this thread's next call. Returns 0 with
// counts[0] = 1 when the grammar is refused, 2 when the range is, and 3 when
// parsing fails.
uint64_t bp_ts_parse(uint64_t language, uint64_t query, const uint8_t *source, size_t len,
                     const uint32_t *range, size_t range_len, uint32_t *counts, size_t counts_len) {
    static _Thread_local TSParser *parser = NULL;
    if (counts_len < 2) return 0;
    counts[0] = 3;
    counts[1] = 0;
    if (!parser) parser = ts_parser_new();
    if (!parser || len > UINT32_MAX) return 0;
    if (ts_parser_language(parser) != as_language(language) &&
        !ts_parser_set_language(parser, as_language(language))) {
        counts[0] = 1;
        return 0;
    }
    TSRange included;
    uint32_t included_count = 0;
    if (range_len >= 6) {
        included.start_byte = range[0];
        included.end_byte = range[1];
        included.start_point = (TSPoint){range[2], range[3]};
        included.end_point = (TSPoint){range[4], range[5]};
        included_count = 1;
    }
    if (!ts_parser_set_included_ranges(parser, included_count ? &included : NULL, included_count)) {
        counts[0] = 2;
        return 0;
    }
    TSTree *tree = ts_parser_parse_string(parser, NULL, (const char *)source, (uint32_t)len);
    if (!tree) {
        ts_parser_reset(parser);
        return 0;
    }
    static _Thread_local BpDoc kept; // each thread reads its document before it parses again
    static _Thread_local Scratch scratch;
    BpDoc *doc = &kept;
    const BpQuery *q = (const BpQuery *)(uintptr_t)query;
    doc->count = doc->matches.len = 0;
    bool ok = flatten(doc, tree, as_language(language), q, &scratch);
    ok = ok && (!q || collect_matches(doc, tree, q, &scratch));
#ifdef BP_VERIFY
    verify(doc, tree, as_language(language), q);
#endif
    ts_tree_delete(tree);
    if (!ok) return 0;
    counts[0] = (uint32_t)doc->count;
    counts[1] = (uint32_t)doc->matches.len;
    return (uint64_t)(uintptr_t)doc;
}

void bp_ts_doc_column(uint64_t handle, uint32_t column, uint32_t *out, size_t len) {
    const BpDoc *doc = as_doc(handle);
    if (column >= COLUMNS || len > doc->count) return;
    memcpy(out, doc->columns + (size_t)column * doc->capacity, len * sizeof(uint32_t));
}

void bp_ts_doc_matches(uint64_t handle, uint32_t *out, size_t len) {
    const BpDoc *doc = as_doc(handle);
    if (len == 0 || len > doc->matches.len) return;
    memcpy(out, doc->matches.items, len * sizeof(uint32_t));
}
