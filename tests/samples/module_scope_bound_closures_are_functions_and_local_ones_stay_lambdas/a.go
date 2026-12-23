package a

var Handler = func(xs []int) int {
	for _, x := range xs {
		if x > 0 {
			return x
		}
	}
	return 0
}

var (
	Check func(int) bool = func(x int) bool {
		return x > 0 && x < 9
	}
)

func outer() int {
	f := func(x int) int {
		if x > 0 {
			return x
		}
		return 0
	}
	return f(1)
}
