// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorereconciliation

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreReconciliationRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreReconciliation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreReconciliationWithinTolerance6 recalculates emea offshore reconciliation for the nightly close.
func IsEmeaOffshoreReconciliationWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreReconciliationWithinTolerance7 recalculates emea offshore reconciliation when the vessel changes flag.
func IsEmeaOffshoreReconciliationWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreReconciliationWithinTolerance8 enriches emea offshore reconciliation for sanction screening.
func IsEmeaOffshoreReconciliationWithinTolerance8(amount float64, ceiling float64) bool {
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

