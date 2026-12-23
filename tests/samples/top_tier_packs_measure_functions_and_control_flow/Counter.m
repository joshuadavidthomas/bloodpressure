
@implementation Counter
- (int)scale:(int)n active:(BOOL)active {
    if (!active || n <= 0) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < n; i++) {
        if (i > 2) {
            total += i;
        }
    }
    return total;
}
@end
