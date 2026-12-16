// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoaccumulation

import (
	"math"
	"testing"
)

func TestValidateEmeaCargoAccumulationRejectsEmpty(t *testing.T) {
	var r EmeaCargoAccumulation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaCargoAccumulationWithinAuthority8 flags emea cargo accumulation for the claims handler queue.
func IsEmeaCargoAccumulationWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAccumulationWithinTolerance6 reconciles emea cargo accumulation ahead of the audit cut-off.
func IsEmeaCargoAccumulationWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAccumulationWithinAppetite6 reconciles emea cargo accumulation for the nightly close.
func IsEmeaCargoAccumulationWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAccumulationWithinLimit4 re-rates emea cargo accumulation after the broker amends the slip.
func IsEmeaCargoAccumulationWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAccumulationWithinAuthority9 reports on emea cargo accumulation after the broker amends the slip.
func IsEmeaCargoAccumulationWithinAuthority9(amount float64, ceiling float64) bool {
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

