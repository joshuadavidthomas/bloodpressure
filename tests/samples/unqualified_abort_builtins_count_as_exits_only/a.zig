fn bare(x: ?u8) void {
    _ = x orelse unreachable;
    @panic("a");
}
fn qualified() void {
    std.debug.panic("a", .{});
    std.process.exit(1);
}
