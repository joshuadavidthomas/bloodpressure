
fn label(n: u32) -> u32 {
    switch n {
        case 0u: { return 0u; }
        case 1u: { return 1u; }
        default: { return 2u; }
    }
}

fn case_default(n: u32) -> u32 {
    switch n {
        case 0u: { return 0u; }
        case 1u: { return 1u; }
        case default: { return 2u; }
    }
}
