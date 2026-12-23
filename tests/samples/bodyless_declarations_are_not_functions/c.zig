
extern fn a() void;
pub extern "c" fn b(x: i32) i32;

fn c(x: i32) i32 {
    if (x > 0) return x;
    return 0;
}
