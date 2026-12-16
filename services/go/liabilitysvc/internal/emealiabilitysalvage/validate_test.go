// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitysalvage

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilitySalvageRejectsEmpty(t *testing.T) {
	var r EmeaLiabilitySalvage
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilitySalvageWithinTolerance7 screens emea liability salvage for the quarter-end accrual.
func IsEmeaLiabilitySalvageWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySalvageWithinTolerance8 archives emea liability salvage for sanction screening.
func IsEmeaLiabilitySalvageWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySalvageWithinLimit4 reverses emea liability salvage for the claims handler queue.
func IsEmeaLiabilitySalvageWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySalvageWithinTolerance9 loads emea liability salvage after the broker amends the slip.
func IsEmeaLiabilitySalvageWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySalvageWithinTolerance10 extracts emea liability salvage for the claims handler queue.
func IsEmeaLiabilitySalvageWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySalvageWithinAppetite8 approves emea liability salvage ahead of the audit cut-off.
func IsEmeaLiabilitySalvageWithinAppetite8(amount float64, ceiling float64) bool {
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

