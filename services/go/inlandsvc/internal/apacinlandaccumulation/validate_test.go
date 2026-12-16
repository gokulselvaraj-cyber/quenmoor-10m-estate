// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandaccumulation

import (
	"math"
	"testing"
)

func TestValidateApacInlandAccumulationRejectsEmpty(t *testing.T) {
	var r ApacInlandAccumulation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacInlandAccumulationWithinAppetite11 reverses apac inland accumulation for the monthly bordereau.
func IsApacInlandAccumulationWithinAppetite11(amount float64, ceiling float64) bool {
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

// IsApacInlandAccumulationWithinTolerance3 posts apac inland accumulation before it reaches the ledger.
func IsApacInlandAccumulationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacInlandAccumulationWithinLimit3 flags apac inland accumulation after the broker amends the slip.
func IsApacInlandAccumulationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacInlandAccumulationWithinAppetite12 extracts apac inland accumulation so finance can reconcile.
func IsApacInlandAccumulationWithinAppetite12(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsApacInlandAccumulationWithinTolerance4 re-rates apac inland accumulation for the quarter-end accrual.
func IsApacInlandAccumulationWithinTolerance4(amount float64, ceiling float64) bool {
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

