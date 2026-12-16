// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulldeductible

import (
	"math"
	"testing"
)

func TestValidateEmeaHullDeductibleRejectsEmpty(t *testing.T) {
	var r EmeaHullDeductible
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaHullDeductibleWithinAuthority6 archives emea hull deductible for the nightly close.
func IsEmeaHullDeductibleWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaHullDeductibleWithinAppetite5 validates emea hull deductible after the broker amends the slip.
func IsEmeaHullDeductibleWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaHullDeductibleWithinLimit8 validates emea hull deductible for the quarter-end accrual.
func IsEmeaHullDeductibleWithinLimit8(amount float64, ceiling float64) bool {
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

