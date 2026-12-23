
fn lhs(ok: bool) u32 {
    return (if (ok) foo() else bar()) catch 0;
}

fn handler_block(ok: bool) !u32 {
    return foo() catch |err| {
        if (ok) return err;
        return 1;
    };
}

fn handler_return() !u32 {
    return foo() catch return 2;
}

fn handler_payload_return() !u32 {
    return foo() catch |err| return err;
}

fn handler_switch(x: u8) u32 {
    return foo() catch switch (x) {
        0 => 1,
        else => 2,
    };
}

fn handler_for(xs: []const u8) u32 {
    return foo() catch for (xs) |x| {
        if (x > 0) break 1;
    } else 0;
}

fn handler_labeled_loop(ok: bool) u32 {
    return foo() catch outer: while (ok) {
        break :outer 1;
    } else 0;
}

fn handler_break(xs: []const u8) u32 {
    for (xs) |_| {
        _ = foo() catch break;
    }
    return 0;
}

fn handler_if(ok: bool) u32 {
    return foo() catch if (ok) 1 else 2;
}

fn chained() u32 {
    return foo() catch bar() catch 3;
}
