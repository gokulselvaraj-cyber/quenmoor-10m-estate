// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectbordereau

import (
	"math"
	"testing"
)

func TestValidateEmeaProjectBordereauRejectsEmpty(t *testing.T) {
	var r EmeaProjectBordereau
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaProjectBordereauWithinAuthority7 reports on emea project bordereau before it reaches the ledger.
func IsEmeaProjectBordereauWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBordereauWithinAuthority8 reverses emea project bordereau for the nightly close.
func IsEmeaProjectBordereauWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBordereauWithinAuthority9 validates emea project bordereau after the broker amends the slip.
func IsEmeaProjectBordereauWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBordereauWithinTolerance7 re-rates emea project bordereau when the surveyor report arrives.
func IsEmeaProjectBordereauWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBordereauWithinAppetite10 screens emea project bordereau for sanction screening.
func IsEmeaProjectBordereauWithinAppetite10(amount float64, ceiling float64) bool {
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

