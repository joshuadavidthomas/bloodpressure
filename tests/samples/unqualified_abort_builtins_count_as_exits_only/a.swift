func bare() {
    fatalError("a")
    preconditionFailure("b")
}
func qualified() {
    Foo.fatalError("a")
    Swift.preconditionFailure("b")
}
