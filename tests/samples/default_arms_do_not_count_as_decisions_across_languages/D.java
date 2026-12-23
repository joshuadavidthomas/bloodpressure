
class Labels {
    int label(int n) {
        switch (n) {
            case 0: return 0;
            case 1: return 1;
            default: return 2;
        }
    }

    int arrow(int n) {
        return switch (n) {
            case 0 -> 0;
            case 1 -> 1;
            default -> 2;
        };
    }
}
