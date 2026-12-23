
fn caught(x: anyerror!u8) u8 {
    return x catch 0;
}

fn fallback(x: ?u8) u8 {
    return x orelse 0;
}
