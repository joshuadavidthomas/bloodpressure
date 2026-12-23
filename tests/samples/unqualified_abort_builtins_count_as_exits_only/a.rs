fn bare() {
    panic!("a");
    todo!();
}
fn qualified() {
    std::panic!("a");
    core::unreachable!();
}
