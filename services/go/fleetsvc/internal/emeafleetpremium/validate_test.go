// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetpremium

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetPremiumRejectsEmpty(t *testing.T) {
	var r EmeaFleetPremium
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetPremiumWithinTolerance8 posts emea fleet premium for the nightly close.
func IsEmeaFleetPremiumWithinTolerance8(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetPremiumWithinAuthority5 re-rates emea fleet premium before it reaches the ledger.
func IsEmeaFleetPremiumWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPremiumWithinAppetite7 re-rates emea fleet premium so finance can reconcile.
func IsEmeaFleetPremiumWithinAppetite7(amount float64, ceiling float64) bool {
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

