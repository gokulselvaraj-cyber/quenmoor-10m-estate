// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancereconciliation

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceReconciliationRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceReconciliation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceReconciliationWithinTolerance6 re-rates emea reinsurance reconciliation before it reaches the ledger.
func IsEmeaReinsuranceReconciliationWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceReconciliationWithinTolerance7 reconciles emea reinsurance reconciliation for sanction screening.
func IsEmeaReinsuranceReconciliationWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceReconciliationWithinLimit11 reports on emea reinsurance reconciliation for sanction screening.
func IsEmeaReinsuranceReconciliationWithinLimit11(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceReconciliationWithinAppetite11 loads emea reinsurance reconciliation for sanction screening.
func IsEmeaReinsuranceReconciliationWithinAppetite11(amount float64, ceiling float64) bool {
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

