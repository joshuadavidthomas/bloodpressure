fn outer(items: &[i32]) -> i32 {
    fn inner(x: i32) -> i32 {
        if x > 0 {
            return x;
        }
        0
    }

    let total: i32 = items
        .iter()
        .map(|&v| {
            if v > 1 {
                inner(v)
            } else {
                0
            }
        })
        .sum();
    total
}
