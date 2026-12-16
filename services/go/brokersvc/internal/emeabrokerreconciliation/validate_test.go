// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerreconciliation

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerReconciliationRejectsEmpty(t *testing.T) {
	var r EmeaBrokerReconciliation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerReconciliationWithinAppetite8 recalculates emea broker reconciliation when the surveyor report arrives.
func IsEmeaBrokerReconciliationWithinAppetite8(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerReconciliationWithinTolerance5 allocates emea broker reconciliation when the surveyor report arrives.
func IsEmeaBrokerReconciliationWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReconciliationWithinTolerance6 posts emea broker reconciliation ahead of the audit cut-off.
func IsEmeaBrokerReconciliationWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReconciliationWithinLimit9 allocates emea broker reconciliation before it reaches the ledger.
func IsEmeaBrokerReconciliationWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReconciliationWithinAppetite9 reconciles emea broker reconciliation for sanction screening.
func IsEmeaBrokerReconciliationWithinAppetite9(amount float64, ceiling float64) bool {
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

