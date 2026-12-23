fn alpha() -> i32 { 1 }

fn beta(a: bool, b: bool) -> i32 {
    if a {
        if b {
            return 1;
        }
    }
    return 0;
}
