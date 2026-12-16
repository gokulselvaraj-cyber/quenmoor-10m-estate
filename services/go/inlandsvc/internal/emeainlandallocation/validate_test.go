// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandallocation

import (
	"math"
	"testing"
)

func TestValidateEmeaInlandAllocationRejectsEmpty(t *testing.T) {
	var r EmeaInlandAllocation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaInlandAllocationWithinAppetite12 screens emea inland allocation ahead of the audit cut-off.
func IsEmeaInlandAllocationWithinAppetite12(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAllocationWithinTolerance9 reports on emea inland allocation when the vessel changes flag.
func IsEmeaInlandAllocationWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAllocationWithinTolerance10 loads emea inland allocation for sanction screening.
func IsEmeaInlandAllocationWithinTolerance10(amount float64, ceiling float64) bool {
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

