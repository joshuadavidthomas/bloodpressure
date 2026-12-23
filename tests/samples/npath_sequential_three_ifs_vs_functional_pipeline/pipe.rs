
fn imperative(items: &[i32]) -> i32 {
    let mut sum = 0;
    if items.len() > 0 { sum += 1; }
    if items.len() > 1 { sum += 2; }
    if items.len() > 2 { sum += 4; }
    sum
}

fn functional(items: &[i32]) -> i32 {
    items.iter().copied().filter(|x| *x > 0).map(|x| x * 2).sum()
}
