fn f() !u8 {
    const x = try g();
    return x;
}
