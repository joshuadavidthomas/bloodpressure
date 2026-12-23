static HANDLER: fn(&[i32]) -> i32 = |xs| {
    for x in xs {
        if *x > 0 {
            return *x;
        }
    }
    0
};

impl S {
    const CHECK: fn(i32) -> bool = |x| x > 0 && x < 9;
}

fn outer() -> i32 {
    const LOCAL: fn(i32) -> i32 = |x| {
        if x > 0 {
            return x;
        }
        0
    };
    let f = |x: i32| {
        if x > 0 {
            return x;
        }
        0
    };
    LOCAL(1) + f(1)
}
