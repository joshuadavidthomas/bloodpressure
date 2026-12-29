
fn chain_if(a: Option<bool>, b: bool, c: bool) {
    if let Some(x) = a
        && b
        && if c { x } else { !x }
    {
        work();
    }
}
