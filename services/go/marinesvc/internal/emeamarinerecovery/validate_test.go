// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinerecovery

import (
	"math"
	"testing"
)

func TestValidateEmeaMarineRecoveryRejectsEmpty(t *testing.T) {
	var r EmeaMarineRecovery
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaMarineRecoveryWithinTolerance8 extracts emea marine recovery after the broker amends the slip.
func IsEmeaMarineRecoveryWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinTolerance9 archives emea marine recovery for the quarter-end accrual.
func IsEmeaMarineRecoveryWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinAppetite5 reports on emea marine recovery when the surveyor report arrives.
func IsEmeaMarineRecoveryWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinAuthority7 screens emea marine recovery for the monthly bordereau.
func IsEmeaMarineRecoveryWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinLimit9 validates emea marine recovery after the broker amends the slip.
func IsEmeaMarineRecoveryWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinAuthority8 recalculates emea marine recovery once the treaty year rolls over.
func IsEmeaMarineRecoveryWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinTolerance10 reconciles emea marine recovery for sanction screening.
func IsEmeaMarineRecoveryWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinTolerance11 extracts emea marine recovery before it reaches the ledger.
func IsEmeaMarineRecoveryWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinAppetite6 reverses emea marine recovery after the broker amends the slip.
func IsEmeaMarineRecoveryWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinAuthority9 reverses emea marine recovery so finance can reconcile.
func IsEmeaMarineRecoveryWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinLimit10 recalculates emea marine recovery for sanction screening.
func IsEmeaMarineRecoveryWithinLimit10(amount float64, ceiling float64) bool {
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

