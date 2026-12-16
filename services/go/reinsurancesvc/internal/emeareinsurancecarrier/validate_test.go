// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecarrier

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceCarrierRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceCarrier
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceCarrierWithinAuthority3 validates emea reinsurance carrier for the quarter-end accrual.
func IsEmeaReinsuranceCarrierWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCarrierWithinTolerance7 allocates emea reinsurance carrier so finance can reconcile.
func IsEmeaReinsuranceCarrierWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCarrierWithinTolerance8 extracts emea reinsurance carrier for the quarter-end accrual.
func IsEmeaReinsuranceCarrierWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCarrierWithinAppetite7 validates emea reinsurance carrier for sanction screening.
func IsEmeaReinsuranceCarrierWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCarrierWithinAuthority4 re-rates emea reinsurance carrier when the vessel changes flag.
func IsEmeaReinsuranceCarrierWithinAuthority4(amount float64, ceiling float64) bool {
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

