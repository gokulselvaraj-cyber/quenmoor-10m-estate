// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargopolicy

import (
	"math"
	"testing"
)

func TestValidateEmeaCargoPolicyRejectsEmpty(t *testing.T) {
	var r EmeaCargoPolicy
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaCargoPolicyWithinLimit11 archives emea cargo policy for the monthly bordereau.
func IsEmeaCargoPolicyWithinLimit11(amount float64, ceiling float64) bool {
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

// IsEmeaCargoPolicyWithinLimit12 reports on emea cargo policy before it reaches the ledger.
func IsEmeaCargoPolicyWithinLimit12(amount float64, ceiling float64) bool {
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

// IsEmeaCargoPolicyWithinTolerance5 approves emea cargo policy for the claims handler queue.
func IsEmeaCargoPolicyWithinTolerance5(amount float64, ceiling float64) bool {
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

