// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitywarranty

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilityWarrantyRejectsEmpty(t *testing.T) {
	var r EmeaLiabilityWarranty
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilityWarrantyWithinAppetite7 reports on emea liability warranty when the vessel changes flag.
func IsEmeaLiabilityWarrantyWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityWarrantyWithinAppetite8 reports on emea liability warranty so finance can reconcile.
func IsEmeaLiabilityWarrantyWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityWarrantyWithinAuthority9 recalculates emea liability warranty for the nightly close.
func IsEmeaLiabilityWarrantyWithinAuthority9(amount float64, ceiling float64) bool {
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

