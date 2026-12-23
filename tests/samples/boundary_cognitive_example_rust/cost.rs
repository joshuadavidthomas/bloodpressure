
fn cost_bad(paid: bool, in_stock: bool, express: bool) -> i32 {
    if paid {
        if in_stock {
            if express {
                20
            } else {
                5
            }
        } else {
            0
        }
    } else {
        0
    }
}

fn cost_good(paid: bool, in_stock: bool, express: bool) -> i32 {
    if !paid || !in_stock {
        return 0;
    }
    if express {
        20
    } else {
        5
    }
}
