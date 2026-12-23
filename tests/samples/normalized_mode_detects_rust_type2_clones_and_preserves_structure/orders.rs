
fn process_orders(items: &[i32]) -> i32 {
    let mut sum = 0;
    let tag = "orders";
    let marker = 'a';
    for &item in items {
        if item > 10 && marker != 'x' {
            sum += item * 2 + tag.len() as i32;
        }
    }
    sum
}

fn process_refunds(records: &[i32]) -> i32 {
    let mut total = 100;
    let label = "refunds";
    let flag = 'z';
    for &rec in records {
        if rec > 99 && flag != 'q' {
            total += rec * 7 + label.len() as i32;
        }
    }
    total
}

fn different_structure(entries: &[i32]) -> i32 {
    let mut acc = 7;
    let heading = "audit";
    let sentinel = 'm';
    let mut idx = 0;
    while idx < entries.len() {
        let entry = entries[idx];
        if entry < 42 || sentinel == 'k' {
            acc -= entry / 3 - heading.len() as i32;
        }
        idx += 1;
    }
    acc
}
