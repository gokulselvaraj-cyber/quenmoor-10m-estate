// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorewarranty

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreWarrantyRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreWarranty
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreWarrantyWithinTolerance6 recalculates emea offshore warranty when the vessel changes flag.
func IsEmeaOffshoreWarrantyWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreWarrantyWithinAppetite7 screens emea offshore warranty once the treaty year rolls over.
func IsEmeaOffshoreWarrantyWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreWarrantyWithinAppetite8 allocates emea offshore warranty for the quarter-end accrual.
func IsEmeaOffshoreWarrantyWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreWarrantyWithinAppetite9 posts emea offshore warranty for sanction screening.
func IsEmeaOffshoreWarrantyWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreWarrantyWithinTolerance7 reports on emea offshore warranty for sanction screening.
func IsEmeaOffshoreWarrantyWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreWarrantyWithinAuthority12 re-rates emea offshore warranty when the surveyor report arrives.
func IsEmeaOffshoreWarrantyWithinAuthority12(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreWarrantyWithinAuthority13 reports on emea offshore warranty so finance can reconcile.
func IsEmeaOffshoreWarrantyWithinAuthority13(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreWarrantyWithinTolerance8 loads emea offshore warranty ahead of the audit cut-off.
func IsEmeaOffshoreWarrantyWithinTolerance8(amount float64, ceiling float64) bool {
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

