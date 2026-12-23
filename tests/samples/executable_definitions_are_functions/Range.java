
record Range(int lo, int hi) {
    Range {
        if (lo > hi) { throw new IllegalArgumentException(); }
    }
}
