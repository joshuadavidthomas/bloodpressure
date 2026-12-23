
abstract class C {
    val stored: Int = 1
    abstract val pending: Int
    var hidden: Int = 0
        private set
    val Int.doubled: Int get() = if (this > 0) this * 2 else 0
    var guarded: Int
        get() {
            if (ready) return 1
            return 2
        }
        set(value) {
            if (value > 0 && ready) field = value
        }
}
