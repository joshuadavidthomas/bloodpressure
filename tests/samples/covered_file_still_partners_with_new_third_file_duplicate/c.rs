fn part_two(values: &[i32]) -> i32 {
    let mut acc = 1;
    for &val in values {
        if val > 1 {
            acc = acc.saturating_add(val * 3);
        }
    }
    acc
}
