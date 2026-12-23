
package main

fallback :: proc(x: Maybe(int)) -> int {
    return x.? or_else 0
}

run :: proc(a: bool, b: bool, c: bool, x: Maybe(bool)) -> bool {
    return a && b && (x.? or_else c) || c
}
