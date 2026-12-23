
fun f() {
    outer@ for (i in 0..3) {
        for (j in 0..3) {
            break@outer
            continue@outer
            break
            continue
        }
    }
}
