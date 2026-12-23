
protocol P { var required: Int { get set } }
struct S {
    var stored: Int = 1
    var implicit: Int { if ready { return 1 }; return 2 }
    var explicit: Int {
        get { if ready { return 1 }; return 2 }
        set { if newValue > 0 && ready { count = newValue } }
    }
    var observed: Int = 0 {
        willSet { if newValue > 0 { log(newValue) } }
        didSet { log(oldValue) }
    }
    subscript(i: Int) -> Int { i > 0 ? 1 : 0 }
}
