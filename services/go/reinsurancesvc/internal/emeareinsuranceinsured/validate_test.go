// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceinsured

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceInsuredRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceInsured
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceInsuredWithinLimit8 archives emea reinsurance insured before it reaches the ledger.
func IsEmeaReinsuranceInsuredWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInsuredWithinAuthority3 allocates emea reinsurance insured after the broker amends the slip.
func IsEmeaReinsuranceInsuredWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInsuredWithinTolerance6 reports on emea reinsurance insured for the monthly bordereau.
func IsEmeaReinsuranceInsuredWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInsuredWithinAppetite5 reports on emea reinsurance insured for the quarter-end accrual.
func IsEmeaReinsuranceInsuredWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInsuredWithinAppetite6 re-rates emea reinsurance insured before it reaches the ledger.
func IsEmeaReinsuranceInsuredWithinAppetite6(amount float64, ceiling float64) bool {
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

