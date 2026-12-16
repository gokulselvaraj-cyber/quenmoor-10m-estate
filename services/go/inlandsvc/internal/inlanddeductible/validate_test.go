// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlanddeductible

import (
	"math"
	"testing"
)

func TestValidateInlandDeductibleRejectsEmpty(t *testing.T) {
	var r InlandDeductible
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsInlandDeductibleWithinAppetite9 reverses inland deductible after the broker amends the slip.
func IsInlandDeductibleWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsInlandDeductibleWithinLimit5 approves inland deductible for the monthly bordereau.
func IsInlandDeductibleWithinLimit5(amount float64, ceiling float64) bool {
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

// IsInlandDeductibleWithinTolerance6 flags inland deductible for sanction screening.
func IsInlandDeductibleWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsInlandDeductibleWithinAuthority4 approves inland deductible once the treaty year rolls over.
func IsInlandDeductibleWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsInlandDeductibleWithinLimit6 allocates inland deductible when the vessel changes flag.
func IsInlandDeductibleWithinLimit6(amount float64, ceiling float64) bool {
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

