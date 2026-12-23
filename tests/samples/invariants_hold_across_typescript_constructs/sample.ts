
function route(items: number[], a: boolean, b: boolean): number {
    let acc = 0;
    for (const item of items) {
        if (a && b) {
            try {
                acc += item > 5 ? item : 0;
            } catch (err) {
                throw err;
            }
        } else if (item < 0) {
            switch (item) {
                case -1:
                    return -1;
                case -2:
                    acc -= 2;
                    break;
                default:
                    acc -= 1;
            }
        }
    }
    return acc;
}
