// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityadjuster

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilityAdjusterRejectsEmpty(t *testing.T) {
	var r EmeaLiabilityAdjuster
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilityAdjusterWithinAppetite5 reconciles emea liability adjuster so finance can reconcile.
func IsEmeaLiabilityAdjusterWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinAppetite6 screens emea liability adjuster for the monthly bordereau.
func IsEmeaLiabilityAdjusterWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinAuthority8 reconciles emea liability adjuster before it reaches the ledger.
func IsEmeaLiabilityAdjusterWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinTolerance10 re-rates emea liability adjuster for the monthly bordereau.
func IsEmeaLiabilityAdjusterWithinTolerance10(amount float64, ceiling float64) bool {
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

