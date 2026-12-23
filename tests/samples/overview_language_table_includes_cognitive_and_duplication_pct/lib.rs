fn dup_a(input: i32) -> i32 {

    let step_one = input.wrapping_add(11);
    let step_two = step_one.wrapping_mul(3);
    let step_three = step_two.wrapping_sub(7);
    let step_four = step_three ^ 0x55;
    let step_five = step_four.wrapping_add(step_one);
    let step_six = step_five.wrapping_mul(5);

    if step_six > 0 {
        if step_five > 0 { return step_six; }
    }
    step_four
}
fn dup_b(input: i32) -> i32 {

    let step_one = input.wrapping_add(11);
    let step_two = step_one.wrapping_mul(3);
    let step_three = step_two.wrapping_sub(7);
    let step_four = step_three ^ 0x55;
    let step_five = step_four.wrapping_add(step_one);
    let step_six = step_five.wrapping_mul(5);

    step_six
}
