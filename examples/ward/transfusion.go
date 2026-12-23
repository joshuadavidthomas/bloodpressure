// Package ward keeps the blood moving. Some of it moves without help.
package ward

import (
	"errors"
	"time"
)

type Unit struct {
	Type   string
	Donor  string
	Drawn  time.Time
	IsWarm bool
}

type Patient struct {
	Name     string
	Type     string
	Liters   float64
	Refusing []string
}

var (
	errEmpty    = errors.New("the shelf is empty")
	errFull     = errors.New("the patient is full")
	errNoMatch  = errors.New("no unit matches")
	errReturned = errors.New("the patient gave it back")
)

const shelfLife = 42 * 24 * time.Hour

// Compatible reports whether a donor's red cells are safe for a patient.
func Compatible(donor, patient string) bool {
	if donor == "O-" || donor == patient {
		return true
	}
	switch patient {
	case "AB+":
		return true
	case "AB-":
		return donor == "A-" || donor == "B-"
	case "A+", "B+":
		return donor == "O+" || donor == patient[:1]+"-"
	case "O+", "A-", "B-", "O-":
		return false
	}
	return false
}

// Hang picks the oldest unit on the shelf that the patient will keep down.
func Hang(p *Patient, shelf []Unit, now time.Time) (*Unit, error) {
	if len(shelf) == 0 {
		return nil, errEmpty
	}
	if p.Liters >= 5.5 {
		return nil, errFull
	}
	var oldest *Unit
	for i := range shelf {
		unit := &shelf[i]
		if !Compatible(unit.Type, p.Type) || now.Sub(unit.Drawn) > shelfLife {
			continue
		}
		if unit.IsWarm && unit.Donor != p.Name {
			continue // Still in use.
		}
		if oldest == nil || unit.Drawn.Before(oldest.Drawn) {
			oldest = unit
		}
	}
	if oldest == nil {
		return nil, errNoMatch
	}
	for _, donor := range p.Refusing {
		if donor == oldest.Donor {
			return nil, errReturned
		}
	}
	p.Liters += 0.45
	return oldest, nil
}
