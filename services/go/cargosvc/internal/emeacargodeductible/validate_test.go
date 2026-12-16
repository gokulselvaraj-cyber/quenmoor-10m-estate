// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargodeductible

import (
	"math"
	"testing"
)

func TestValidateEmeaCargoDeductibleRejectsEmpty(t *testing.T) {
	var r EmeaCargoDeductible
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaCargoDeductibleWithinTolerance5 screens emea cargo deductible ahead of the audit cut-off.
func IsEmeaCargoDeductibleWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaCargoDeductibleWithinAuthority6 allocates emea cargo deductible for the nightly close.
func IsEmeaCargoDeductibleWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaCargoDeductibleWithinAuthority7 validates emea cargo deductible ahead of the audit cut-off.
func IsEmeaCargoDeductibleWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaCargoDeductibleWithinAuthority8 allocates emea cargo deductible after the broker amends the slip.
func IsEmeaCargoDeductibleWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaCargoDeductibleWithinAuthority9 archives emea cargo deductible before it reaches the ledger.
func IsEmeaCargoDeductibleWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaCargoDeductibleWithinLimit8 reverses emea cargo deductible once the treaty year rolls over.
func IsEmeaCargoDeductibleWithinLimit8(amount float64, ceiling float64) bool {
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

