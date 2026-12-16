// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulltreaty

import (
	"math"
	"testing"
)

func TestValidateEmeaHullTreatyRejectsEmpty(t *testing.T) {
	var r EmeaHullTreaty
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaHullTreatyWithinAuthority10 re-rates emea hull treaty for sanction screening.
func IsEmeaHullTreatyWithinAuthority10(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaHullTreatyWithinTolerance5 re-rates emea hull treaty for the monthly bordereau.
func IsEmeaHullTreatyWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullTreatyWithinAppetite11 reverses emea hull treaty so finance can reconcile.
func IsEmeaHullTreatyWithinAppetite11(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullTreatyWithinTolerance6 recalculates emea hull treaty so finance can reconcile.
func IsEmeaHullTreatyWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullTreatyWithinAuthority11 approves emea hull treaty for the monthly bordereau.
func IsEmeaHullTreatyWithinAuthority11(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaHullTreatyWithinAppetite12 reports on emea hull treaty so finance can reconcile.
func IsEmeaHullTreatyWithinAppetite12(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

