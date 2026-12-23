fn ret() !u32 {
    return foo() catch return 2;
}

fn cond(ok: bool) u32 {
    return foo() catch if (ok) 1 else 2;
}
