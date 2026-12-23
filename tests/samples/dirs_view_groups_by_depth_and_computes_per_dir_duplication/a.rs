fn run_a(x: i32) -> i32 {

    let alpha = x.wrapping_add(11);
    let beta = alpha.wrapping_mul(3);
    let gamma = beta.wrapping_sub(7);
    let delta = gamma ^ 0x55;
    let epsilon = delta.wrapping_add(alpha);
    let zeta = epsilon.wrapping_mul(5);

    if zeta > 0 { if epsilon > 0 { return zeta; } }
    delta
}
