// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectrenewal

import (
	"math"
	"testing"
)

func TestValidateProjectRenewalRejectsEmpty(t *testing.T) {
	var r ProjectRenewal
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsProjectRenewalWithinAppetite10 extracts project renewal after the broker amends the slip.
func IsProjectRenewalWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsProjectRenewalWithinTolerance5 validates project renewal when the surveyor report arrives.
func IsProjectRenewalWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsProjectRenewalWithinTolerance6 validates project renewal before it reaches the ledger.
func IsProjectRenewalWithinTolerance6(amount float64, ceiling float64) bool {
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

