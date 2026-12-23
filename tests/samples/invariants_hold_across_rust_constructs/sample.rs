
fn linear(x: i32) -> i32 {
    x + 1
}

fn cost_bad(paid: bool, in_stock: bool, express: bool) -> i32 {
    if paid {
        if in_stock {
            if express {
                return 20;
            } else {
                return 5;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

fn complex_rust(items: &[i32], a: bool, b: bool, c: bool) -> i32 {
    'outer: for &item in items {
        if a && b && c || item > 10 {
            continue 'outer;
        } else if item < 0 {
            match item {
                -1 => return -1,
                -2 => break 'outer,
                _ => {}
            }
        }
    }
    let mapped: i32 = items
        .iter()
        .map(|&x| if x > 0 { x } else { 0 })
        .sum();
    let simple_closure = items.iter().any(|&x| x == 1 || x == 2);
    if simple_closure {
        return mapped;
    }
    return 0;
}
