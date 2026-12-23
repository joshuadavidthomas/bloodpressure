test "adds things" {
    if (add(1) != 1) return error.Bad;
}

test {
    for (items) |item| {
        if (item == 0) return;
    }
}

test add {
    _ = add(1);
}

fn add(a: i32) i32 {
    return a;
}
