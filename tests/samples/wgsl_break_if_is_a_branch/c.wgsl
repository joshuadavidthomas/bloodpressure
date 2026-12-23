
fn count(x: i32) -> i32 {
    var i = 0;
    loop {
        i = i + 1;
        continuing {
            break if i > x;
        }
    }
    return i;
}
