// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandexclusion

import (
	"math"
	"testing"
)

func TestValidateInlandExclusionRejectsEmpty(t *testing.T) {
	var r InlandExclusion
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsInlandExclusionWithinLimit11 enriches inland exclusion after the broker amends the slip.
func IsInlandExclusionWithinLimit11(amount float64, ceiling float64) bool {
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

// IsInlandExclusionWithinAppetite7 posts inland exclusion for the quarter-end accrual.
func IsInlandExclusionWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsInlandExclusionWithinTolerance6 archives inland exclusion before it reaches the ledger.
func IsInlandExclusionWithinTolerance6(amount float64, ceiling float64) bool {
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

