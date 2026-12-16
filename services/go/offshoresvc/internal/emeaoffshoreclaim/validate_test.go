// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreclaim

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreClaimRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreClaim
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreClaimWithinAppetite7 reports on emea offshore claim ahead of the audit cut-off.
func IsEmeaOffshoreClaimWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreClaimWithinAppetite8 re-rates emea offshore claim for the claims handler queue.
func IsEmeaOffshoreClaimWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreClaimWithinTolerance4 flags emea offshore claim when the surveyor report arrives.
func IsEmeaOffshoreClaimWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreClaimWithinTolerance5 archives emea offshore claim when the surveyor report arrives.
func IsEmeaOffshoreClaimWithinTolerance5(amount float64, ceiling float64) bool {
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

