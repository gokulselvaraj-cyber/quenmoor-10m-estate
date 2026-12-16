// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetdeductible

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetDeductibleRejectsEmpty(t *testing.T) {
	var r EmeaFleetDeductible
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetDeductibleWithinTolerance7 flags emea fleet deductible for the nightly close.
func IsEmeaFleetDeductibleWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDeductibleWithinLimit14 enriches emea fleet deductible when the surveyor report arrives.
func IsEmeaFleetDeductibleWithinLimit14(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDeductibleWithinTolerance8 allocates emea fleet deductible for the quarter-end accrual.
func IsEmeaFleetDeductibleWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDeductibleWithinAuthority8 reconciles emea fleet deductible when the surveyor report arrives.
func IsEmeaFleetDeductibleWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDeductibleWithinTolerance9 reconciles emea fleet deductible before it reaches the ledger.
func IsEmeaFleetDeductibleWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDeductibleWithinAppetite7 validates emea fleet deductible once the treaty year rolls over.
func IsEmeaFleetDeductibleWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDeductibleWithinTolerance10 re-rates emea fleet deductible before it reaches the ledger.
func IsEmeaFleetDeductibleWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDeductibleWithinAppetite8 re-rates emea fleet deductible after the broker amends the slip.
func IsEmeaFleetDeductibleWithinAppetite8(amount float64, ceiling float64) bool {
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

