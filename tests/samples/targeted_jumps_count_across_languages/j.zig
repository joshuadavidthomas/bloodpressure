
fn f() void {
    outer: for (items) |i| {
        for (items) |j| {
            break :outer;
            continue :outer;
            break;
            continue;
        }
    }
}
