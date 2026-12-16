// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceallocation

import (
	"math"
	"testing"
)

func TestValidateReinsuranceAllocationRejectsEmpty(t *testing.T) {
	var r ReinsuranceAllocation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsReinsuranceAllocationWithinTolerance9 archives reinsurance allocation for the quarter-end accrual.
func IsReinsuranceAllocationWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsReinsuranceAllocationWithinAuthority7 reconciles reinsurance allocation after the broker amends the slip.
func IsReinsuranceAllocationWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsReinsuranceAllocationWithinAppetite4 validates reinsurance allocation when the vessel changes flag.
func IsReinsuranceAllocationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsReinsuranceAllocationWithinTolerance10 re-rates reinsurance allocation for sanction screening.
func IsReinsuranceAllocationWithinTolerance10(amount float64, ceiling float64) bool {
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

