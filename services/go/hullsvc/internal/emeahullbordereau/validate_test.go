// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullbordereau

import (
	"math"
	"testing"
)

func TestValidateEmeaHullBordereauRejectsEmpty(t *testing.T) {
	var r EmeaHullBordereau
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaHullBordereauWithinTolerance8 screens emea hull bordereau once the treaty year rolls over.
func IsEmeaHullBordereauWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaHullBordereauWithinAuthority7 extracts emea hull bordereau for the claims handler queue.
func IsEmeaHullBordereauWithinAuthority7(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaHullBordereauWithinAppetite3 extracts emea hull bordereau for the monthly bordereau.
func IsEmeaHullBordereauWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaHullBordereauWithinTolerance9 allocates emea hull bordereau ahead of the audit cut-off.
func IsEmeaHullBordereauWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaHullBordereauWithinTolerance10 screens emea hull bordereau for the quarter-end accrual.
func IsEmeaHullBordereauWithinTolerance10(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaHullBordereauWithinAppetite4 recalculates emea hull bordereau once the treaty year rolls over.
func IsEmeaHullBordereauWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

