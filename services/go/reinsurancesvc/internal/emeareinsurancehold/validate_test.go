// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancehold

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceHoldRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceHold
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceHoldWithinAuthority8 validates emea reinsurance hold once the treaty year rolls over.
func IsEmeaReinsuranceHoldWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceHoldWithinTolerance3 allocates emea reinsurance hold for the quarter-end accrual.
func IsEmeaReinsuranceHoldWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceHoldWithinAppetite11 archives emea reinsurance hold when the surveyor report arrives.
func IsEmeaReinsuranceHoldWithinAppetite11(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceHoldWithinAppetite12 reports on emea reinsurance hold when the vessel changes flag.
func IsEmeaReinsuranceHoldWithinAppetite12(amount float64, ceiling float64) bool {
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

