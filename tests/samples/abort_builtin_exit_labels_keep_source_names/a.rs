fn f(x: u8) {
    match x {
        0 => panic!("zero"),
        1 => unreachable!(),
        2 => todo!(),
        _ => unimplemented!(),
    }
}
