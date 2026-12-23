
fn label(n: u8) u8 {
    return switch (n) {
        0 => 0,
        1 => 1,
        else => 2,
    };
}

fn inline_label(n: u8) u8 {
    return switch (n) {
        0 => 0,
        1 => 1,
        inline else => 2,
    };
}
