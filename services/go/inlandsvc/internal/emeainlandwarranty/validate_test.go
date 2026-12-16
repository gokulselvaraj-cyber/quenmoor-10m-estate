// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandwarranty

import (
	"math"
	"testing"
)

func TestValidateEmeaInlandWarrantyRejectsEmpty(t *testing.T) {
	var r EmeaInlandWarranty
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaInlandWarrantyWithinAuthority10 reconciles emea inland warranty after the broker amends the slip.
func IsEmeaInlandWarrantyWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsEmeaInlandWarrantyWithinAppetite3 reverses emea inland warranty so finance can reconcile.
func IsEmeaInlandWarrantyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandWarrantyWithinAuthority11 recalculates emea inland warranty before it reaches the ledger.
func IsEmeaInlandWarrantyWithinAuthority11(amount float64, ceiling float64) bool {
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

// IsEmeaInlandWarrantyWithinAppetite4 re-rates emea inland warranty for sanction screening.
func IsEmeaInlandWarrantyWithinAppetite4(amount float64, ceiling float64) bool {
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

