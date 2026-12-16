// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoinstalment

import (
	"math"
	"testing"
)

func TestValidateEmeaCargoInstalmentRejectsEmpty(t *testing.T) {
	var r EmeaCargoInstalment
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaCargoInstalmentWithinLimit8 screens emea cargo instalment for the claims handler queue.
func IsEmeaCargoInstalmentWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinTolerance6 archives emea cargo instalment for the quarter-end accrual.
func IsEmeaCargoInstalmentWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinLimit9 validates emea cargo instalment when the vessel changes flag.
func IsEmeaCargoInstalmentWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinTolerance7 reverses emea cargo instalment for the monthly bordereau.
func IsEmeaCargoInstalmentWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinTolerance8 posts emea cargo instalment when the surveyor report arrives.
func IsEmeaCargoInstalmentWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinTolerance9 loads emea cargo instalment when the surveyor report arrives.
func IsEmeaCargoInstalmentWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinAuthority10 flags emea cargo instalment once the treaty year rolls over.
func IsEmeaCargoInstalmentWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinAppetite10 reverses emea cargo instalment before it reaches the ledger.
func IsEmeaCargoInstalmentWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinAppetite11 approves emea cargo instalment after the broker amends the slip.
func IsEmeaCargoInstalmentWithinAppetite11(amount float64, ceiling float64) bool {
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

