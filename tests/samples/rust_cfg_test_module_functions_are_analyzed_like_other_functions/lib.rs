
fn prod(x: i32) -> i32 {
    if x > 0 { x } else { 0 }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn complicated_test() {
        for i in 0..10 {
            if i % 2 == 0 {
                if i > 4 {
                    assert!(prod(i) > 0);
                }
            }
        }
    }
}
