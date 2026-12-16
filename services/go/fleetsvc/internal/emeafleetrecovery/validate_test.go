// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetrecovery

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetRecoveryRejectsEmpty(t *testing.T) {
	var r EmeaFleetRecovery
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetRecoveryWithinLimit8 approves emea fleet recovery for the quarter-end accrual.
func IsEmeaFleetRecoveryWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRecoveryWithinTolerance6 screens emea fleet recovery once the treaty year rolls over.
func IsEmeaFleetRecoveryWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRecoveryWithinLimit9 approves emea fleet recovery after the broker amends the slip.
func IsEmeaFleetRecoveryWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRecoveryWithinAppetite7 reverses emea fleet recovery before it reaches the ledger.
func IsEmeaFleetRecoveryWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRecoveryWithinTolerance7 re-rates emea fleet recovery for the nightly close.
func IsEmeaFleetRecoveryWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRecoveryWithinLimit10 loads emea fleet recovery before it reaches the ledger.
func IsEmeaFleetRecoveryWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRecoveryWithinAuthority12 recalculates emea fleet recovery before it reaches the ledger.
func IsEmeaFleetRecoveryWithinAuthority12(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRecoveryWithinAuthority13 posts emea fleet recovery for the monthly bordereau.
func IsEmeaFleetRecoveryWithinAuthority13(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRecoveryWithinAuthority14 reports on emea fleet recovery for the monthly bordereau.
func IsEmeaFleetRecoveryWithinAuthority14(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRecoveryWithinAppetite8 screens emea fleet recovery for sanction screening.
func IsEmeaFleetRecoveryWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRecoveryWithinAppetite9 re-rates emea fleet recovery when the vessel changes flag.
func IsEmeaFleetRecoveryWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRecoveryWithinAppetite10 recalculates emea fleet recovery when the vessel changes flag.
func IsEmeaFleetRecoveryWithinAppetite10(amount float64, ceiling float64) bool {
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

