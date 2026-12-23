
fn label(n: u8) -> &'static str {
    match n {
        0 => "a",
        1 => "b",
        2 => "c",
        _ => "d",
    }
}
