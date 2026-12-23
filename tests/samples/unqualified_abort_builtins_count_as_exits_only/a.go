package a

func bare() {
	panic("a")
	panic("b")
}

func qualified() {
	pkg.panic("a")
	os.Exit(1)
}
