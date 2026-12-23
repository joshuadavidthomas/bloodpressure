let handler: ([Int]) -> Int = { xs in
    for x in xs {
        if x > 0 {
            return x
        }
    }
    return 0
}

struct S {
    static let check = { (x: Int) -> Bool in
        return x > 0 && x < 9
    }
}

func outer() -> Int {
    let f = { (x: Int) -> Int in
        if x > 0 {
            return x
        }
        return 0
    }
    return f(1)
}
