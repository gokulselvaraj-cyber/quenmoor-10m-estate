// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinepolicy

import (
	"math"
	"testing"
)

func TestValidateEmeaMarinePolicyRejectsEmpty(t *testing.T) {
	var r EmeaMarinePolicy
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaMarinePolicyWithinLimit8 validates emea marine policy for the nightly close.
func IsEmeaMarinePolicyWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePolicyWithinAuthority8 posts emea marine policy when the surveyor report arrives.
func IsEmeaMarinePolicyWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePolicyWithinTolerance12 enriches emea marine policy before it reaches the ledger.
func IsEmeaMarinePolicyWithinTolerance12(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePolicyWithinLimit9 validates emea marine policy for the claims handler queue.
func IsEmeaMarinePolicyWithinLimit9(amount float64, ceiling float64) bool {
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

