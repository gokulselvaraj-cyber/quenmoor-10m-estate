// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancevoyage

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceVoyageRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceVoyage
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceVoyageWithinAuthority8 enriches emea reinsurance voyage for the monthly bordereau.
func IsEmeaReinsuranceVoyageWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVoyageWithinAuthority9 loads emea reinsurance voyage after the broker amends the slip.
func IsEmeaReinsuranceVoyageWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVoyageWithinAuthority10 screens emea reinsurance voyage for the nightly close.
func IsEmeaReinsuranceVoyageWithinAuthority10(amount float64, ceiling float64) bool {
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

