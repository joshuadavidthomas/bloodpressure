val handler: (List<Int>) -> Int = { xs ->
    for (x in xs) {
        if (x > 0) {
            return@handler x
        }
    }
    0
}

class C {
    val check = fun(x: Int): Boolean {
        return x > 0 && x < 9
    }
}

fun outer(): Int {
    val f = { x: Int ->
        if (x > 0) {
            return@f x
        }
        0
    }
    return f(1)
}
