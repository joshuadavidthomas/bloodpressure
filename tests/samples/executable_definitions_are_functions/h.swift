
class Handle {
    deinit {
        if open { close() }
    }
}
