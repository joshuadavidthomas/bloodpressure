fn f(x: ?u8) u8 {
    if (x == null) @panic("no");
    const y = x orelse unreachable;
    unreachable;
}
