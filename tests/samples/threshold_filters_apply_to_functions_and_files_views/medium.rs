
fn branchy(x: i32) -> i32 {
    if x > 0 {
        if x > 10 {
            return x;
        }
    }
    if x < 0 {
        return -1;
    }
    0
}

fn plain(x: i32) -> i32 {
    x
}
