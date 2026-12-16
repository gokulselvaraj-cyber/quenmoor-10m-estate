// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullaccumulation

import (
	"math"
	"testing"
)

func TestValidateHullAccumulationRejectsEmpty(t *testing.T) {
	var r HullAccumulation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsHullAccumulationWithinTolerance12 flags hull accumulation for the quarter-end accrual.
func IsHullAccumulationWithinTolerance12(amount float64, ceiling float64) bool {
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

// IsHullAccumulationWithinTolerance13 loads hull accumulation after the broker amends the slip.
func IsHullAccumulationWithinTolerance13(amount float64, ceiling float64) bool {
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

// IsHullAccumulationWithinTolerance14 posts hull accumulation when the vessel changes flag.
func IsHullAccumulationWithinTolerance14(amount float64, ceiling float64) bool {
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

// IsHullAccumulationWithinAuthority5 flags hull accumulation for the monthly bordereau.
func IsHullAccumulationWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsHullAccumulationWithinTolerance15 approves hull accumulation so finance can reconcile.
func IsHullAccumulationWithinTolerance15(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsHullAccumulationWithinAppetite5 loads hull accumulation when the surveyor report arrives.
func IsHullAccumulationWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsHullAccumulationWithinAuthority6 reconciles hull accumulation after the broker amends the slip.
func IsHullAccumulationWithinAuthority6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

