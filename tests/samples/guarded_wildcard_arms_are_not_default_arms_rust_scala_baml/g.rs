
fn guarded(n: i32) -> i32 {
    match n {
        0 => 0,
        _ if n > 0 => 1,
        _ => 2,
    }
}

fn plain(n: i32) -> i32 {
    match n {
        0 => 0,
        _ => 2,
    }
}
