// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitysettlement

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilitySettlementRejectsEmpty(t *testing.T) {
	var r EmeaLiabilitySettlement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilitySettlementWithinTolerance10 re-rates emea liability settlement when the vessel changes flag.
func IsEmeaLiabilitySettlementWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySettlementWithinAuthority7 validates emea liability settlement after the broker amends the slip.
func IsEmeaLiabilitySettlementWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySettlementWithinLimit9 recalculates emea liability settlement before it reaches the ledger.
func IsEmeaLiabilitySettlementWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySettlementWithinAppetite8 extracts emea liability settlement when the surveyor report arrives.
func IsEmeaLiabilitySettlementWithinAppetite8(amount float64, ceiling float64) bool {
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

