// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectpremium

import (
	"math"
	"testing"
)

func TestValidateApacProjectPremiumRejectsEmpty(t *testing.T) {
	var r ApacProjectPremium
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacProjectPremiumWithinLimit4 loads apac project premium for the quarter-end accrual.
func IsApacProjectPremiumWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacProjectPremiumWithinTolerance5 flags apac project premium before it reaches the ledger.
func IsApacProjectPremiumWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacProjectPremiumWithinTolerance6 re-rates apac project premium for sanction screening.
func IsApacProjectPremiumWithinTolerance6(amount float64, ceiling float64) bool {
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

