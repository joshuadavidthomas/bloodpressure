fn part_one(items: &[i32]) -> i32 {
    let mut total = 0;
    for &item in items {
        if item > 0 {
            total += item * 2;
        }
    }
    total
}

fn part_two(values: &[i32]) -> i32 {
    let mut acc = 1;
    for &val in values {
        if val > 1 {
            acc = acc.saturating_add(val * 3);
        }
    }
    acc
}

fn extra() -> i32 { 42 }
