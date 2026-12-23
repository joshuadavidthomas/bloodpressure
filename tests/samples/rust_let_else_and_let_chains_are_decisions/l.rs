
fn let_else(v: Option<i32>) -> i32 {
    let Some(x) = v else { return 0; };
    x
}

fn chain(v: Option<i32>, w: Option<i32>) -> i32 {
    if let Some(x) = v && x > 0 && let Some(y) = w {
        return x + y;
    }
    0
}

fn plain(a: bool, b: bool, c: bool) -> i32 {
    if a && b && c {
        return 1;
    }
    0
}
