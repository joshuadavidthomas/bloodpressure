fun bare() {
    error("a")
    TODO("b")
}
fun qualified() {
    kotlin.error("a")
    Foo.TODO()
}
