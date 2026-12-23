
package cost

func costBad(paid, inStock, express bool) int {
	if paid {
		if inStock {
			if express {
				return 20
			} else {
				return 5
			}
		} else {
			return 0
		}
	} else {
		return 0
	}
}

func costGood(paid, inStock, express bool) int {
	if !paid || !inStock {
		return 0
	}
	if express {
		return 20
	} else {
		return 5
	}
}
