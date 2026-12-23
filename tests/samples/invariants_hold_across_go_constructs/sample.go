
package sample

func dispatch(items []int, a bool, b bool) int {
    sum := 0
outer:
    for _, item := range items {
        if a && b || item > 10 {
            continue outer
        } else if item < 0 {
            switch item {
            case -1:
                return -1
            case -2:
                sum += 2
            default:
                sum += 1
            }
        } else {
            sum += item
        }
    }
    return sum
}
