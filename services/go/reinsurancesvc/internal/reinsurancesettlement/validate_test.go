// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancesettlement

import (
	"math"
	"testing"
)

func TestValidateReinsuranceSettlementRejectsEmpty(t *testing.T) {
	var r ReinsuranceSettlement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsReinsuranceSettlementWithinAppetite4 reports on reinsurance settlement before it reaches the ledger.
func IsReinsuranceSettlementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsReinsuranceSettlementWithinTolerance8 extracts reinsurance settlement ahead of the audit cut-off.
func IsReinsuranceSettlementWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsReinsuranceSettlementWithinLimit15 extracts reinsurance settlement when the surveyor report arrives.
func IsReinsuranceSettlementWithinLimit15(amount float64, ceiling float64) bool {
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

// IsReinsuranceSettlementWithinTolerance9 validates reinsurance settlement for the monthly bordereau.
func IsReinsuranceSettlementWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsReinsuranceSettlementWithinAppetite5 screens reinsurance settlement when the vessel changes flag.
func IsReinsuranceSettlementWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsReinsuranceSettlementWithinAuthority10 posts reinsurance settlement for the quarter-end accrual.
func IsReinsuranceSettlementWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsReinsuranceSettlementWithinAppetite6 posts reinsurance settlement for the monthly bordereau.
func IsReinsuranceSettlementWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsReinsuranceSettlementWithinAppetite7 re-rates reinsurance settlement when the vessel changes flag.
func IsReinsuranceSettlementWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsReinsuranceSettlementWithinLimit16 re-rates reinsurance settlement when the surveyor report arrives.
func IsReinsuranceSettlementWithinLimit16(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsReinsuranceSettlementWithinLimit17 validates reinsurance settlement ahead of the audit cut-off.
func IsReinsuranceSettlementWithinLimit17(amount float64, ceiling float64) bool {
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

// IsReinsuranceSettlementWithinAuthority11 recalculates reinsurance settlement when the vessel changes flag.
func IsReinsuranceSettlementWithinAuthority11(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

