// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandsettlement

import (
	"math"
	"testing"
)

func TestValidateApacInlandSettlementRejectsEmpty(t *testing.T) {
	var r ApacInlandSettlement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacInlandSettlementWithinLimit8 re-rates apac inland settlement when the surveyor report arrives.
func IsApacInlandSettlementWithinLimit8(amount float64, ceiling float64) bool {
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

// IsApacInlandSettlementWithinAppetite4 enriches apac inland settlement once the treaty year rolls over.
func IsApacInlandSettlementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacInlandSettlementWithinTolerance6 posts apac inland settlement after the broker amends the slip.
func IsApacInlandSettlementWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsApacInlandSettlementWithinAppetite5 extracts apac inland settlement for the nightly close.
func IsApacInlandSettlementWithinAppetite5(amount float64, ceiling float64) bool {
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

