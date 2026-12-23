
fn pick(x: u8) u8 {
    return if (x > 0) 1 else 2;
}

fn chain(x: u8) u8 {
    return if (x > 0) 1 else if (x < 5) 2 else 3;
}

fn unwrap(x: ?u8) u8 {
    return if (x) |v| v else 0;
}

fn else_exit(x: ?u8) u8 {
    const v = if (x) |v| v else return 0;
    return v;
}
