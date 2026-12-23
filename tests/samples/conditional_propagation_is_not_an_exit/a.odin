package a

f :: proc() -> (int, bool) {
	x := g() or_return
	return x, true
}
