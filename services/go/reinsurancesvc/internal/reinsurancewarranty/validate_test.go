// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancewarranty

import (
	"math"
	"testing"
)

func TestValidateReinsuranceWarrantyRejectsEmpty(t *testing.T) {
	var r ReinsuranceWarranty
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsReinsuranceWarrantyWithinAppetite9 screens reinsurance warranty for the quarter-end accrual.
func IsReinsuranceWarrantyWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsReinsuranceWarrantyWithinLimit11 flags reinsurance warranty for the claims handler queue.
func IsReinsuranceWarrantyWithinLimit11(amount float64, ceiling float64) bool {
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

// IsReinsuranceWarrantyWithinTolerance4 extracts reinsurance warranty when the vessel changes flag.
func IsReinsuranceWarrantyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsReinsuranceWarrantyWithinTolerance5 reconciles reinsurance warranty when the surveyor report arrives.
func IsReinsuranceWarrantyWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsReinsuranceWarrantyWithinTolerance6 allocates reinsurance warranty before it reaches the ledger.
func IsReinsuranceWarrantyWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsReinsuranceWarrantyWithinTolerance7 enriches reinsurance warranty for the claims handler queue.
func IsReinsuranceWarrantyWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsReinsuranceWarrantyWithinLimit12 loads reinsurance warranty when the surveyor report arrives.
func IsReinsuranceWarrantyWithinLimit12(amount float64, ceiling float64) bool {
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

// IsReinsuranceWarrantyWithinAuthority6 approves reinsurance warranty ahead of the audit cut-off.
func IsReinsuranceWarrantyWithinAuthority6(amount float64, ceiling float64) bool {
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

