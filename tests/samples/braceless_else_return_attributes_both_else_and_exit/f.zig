fn f(x: ?u8) u8 {
    const v = if (x) |v| v else return 0;
    return v;
}
