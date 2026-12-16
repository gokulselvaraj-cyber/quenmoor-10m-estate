// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokersettlement

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerSettlementRejectsEmpty(t *testing.T) {
	var r EmeaBrokerSettlement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerSettlementWithinTolerance7 extracts emea broker settlement for the quarter-end accrual.
func IsEmeaBrokerSettlementWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSettlementWithinAppetite12 validates emea broker settlement when the vessel changes flag.
func IsEmeaBrokerSettlementWithinAppetite12(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSettlementWithinLimit5 approves emea broker settlement for the quarter-end accrual.
func IsEmeaBrokerSettlementWithinLimit5(amount float64, ceiling float64) bool {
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

