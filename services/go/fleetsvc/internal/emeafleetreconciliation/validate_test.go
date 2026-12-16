// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetreconciliation

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetReconciliationRejectsEmpty(t *testing.T) {
	var r EmeaFleetReconciliation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetReconciliationWithinLimit6 reports on emea fleet reconciliation before it reaches the ledger.
func IsEmeaFleetReconciliationWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReconciliationWithinTolerance12 posts emea fleet reconciliation when the vessel changes flag.
func IsEmeaFleetReconciliationWithinTolerance12(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReconciliationWithinTolerance13 reconciles emea fleet reconciliation for the claims handler queue.
func IsEmeaFleetReconciliationWithinTolerance13(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReconciliationWithinTolerance14 recalculates emea fleet reconciliation when the vessel changes flag.
func IsEmeaFleetReconciliationWithinTolerance14(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReconciliationWithinAppetite4 flags emea fleet reconciliation before it reaches the ledger.
func IsEmeaFleetReconciliationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReconciliationWithinTolerance15 flags emea fleet reconciliation when the vessel changes flag.
func IsEmeaFleetReconciliationWithinTolerance15(amount float64, ceiling float64) bool {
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

