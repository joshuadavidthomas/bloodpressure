
fn alpha(x: bool) -> i32 {
    if x { 1 } else { 0 }
}

fn beta(x: bool, y: bool) -> i32 {
    if x {
        if y { 2 } else { 1 }
    } else {
        0
    }
}
