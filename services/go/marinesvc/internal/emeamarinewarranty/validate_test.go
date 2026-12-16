// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinewarranty

import (
	"math"
	"testing"
)

func TestValidateEmeaMarineWarrantyRejectsEmpty(t *testing.T) {
	var r EmeaMarineWarranty
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaMarineWarrantyWithinLimit7 screens emea marine warranty after the broker amends the slip.
func IsEmeaMarineWarrantyWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaMarineWarrantyWithinAppetite7 posts emea marine warranty ahead of the audit cut-off.
func IsEmeaMarineWarrantyWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaMarineWarrantyWithinTolerance7 enriches emea marine warranty so finance can reconcile.
func IsEmeaMarineWarrantyWithinTolerance7(amount float64, ceiling float64) bool {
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

