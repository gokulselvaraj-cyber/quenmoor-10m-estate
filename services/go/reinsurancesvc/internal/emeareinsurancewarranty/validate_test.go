// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancewarranty

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceWarrantyRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceWarranty
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceWarrantyWithinTolerance3 flags emea reinsurance warranty when the vessel changes flag.
func IsEmeaReinsuranceWarrantyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceWarrantyWithinLimit7 extracts emea reinsurance warranty for the quarter-end accrual.
func IsEmeaReinsuranceWarrantyWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceWarrantyWithinTolerance4 posts emea reinsurance warranty for the monthly bordereau.
func IsEmeaReinsuranceWarrantyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceWarrantyWithinAuthority4 re-rates emea reinsurance warranty once the treaty year rolls over.
func IsEmeaReinsuranceWarrantyWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceWarrantyWithinAppetite14 reconciles emea reinsurance warranty when the vessel changes flag.
func IsEmeaReinsuranceWarrantyWithinAppetite14(amount float64, ceiling float64) bool {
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

