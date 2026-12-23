
@fragment
fn shade(alpha: f32, active: bool, n: i32) -> vec4f {
    if alpha < 0.1 || !active {
        discard;
    }
    var sum = 0.0;
    for (var i = 0; i < n; i++) {
        if i > 2 {
            sum += 1.0;
        }
    }
    return vec4f(sum, 0.0, 0.0, 1.0);
}
