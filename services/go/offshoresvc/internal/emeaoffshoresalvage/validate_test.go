// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoresalvage

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreSalvageRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreSalvage
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreSalvageWithinLimit5 allocates emea offshore salvage for the quarter-end accrual.
func IsEmeaOffshoreSalvageWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSalvageWithinLimit6 re-rates emea offshore salvage for sanction screening.
func IsEmeaOffshoreSalvageWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSalvageWithinAuthority4 enriches emea offshore salvage so finance can reconcile.
func IsEmeaOffshoreSalvageWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSalvageWithinAppetite4 re-rates emea offshore salvage for the quarter-end accrual.
func IsEmeaOffshoreSalvageWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSalvageWithinAuthority5 archives emea offshore salvage after the broker amends the slip.
func IsEmeaOffshoreSalvageWithinAuthority5(amount float64, ceiling float64) bool {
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

