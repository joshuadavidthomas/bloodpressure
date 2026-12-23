
package main

scale :: proc(n: int, active: bool) -> int {
    if !active || n <= 0 {
        return 0
    }
    total := 0
    for i := 0; i < n; i += 1 {
        if i > 2 {
            total += i
        }
    }
    return total
}
