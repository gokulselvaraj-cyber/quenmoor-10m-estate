// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectreconciliation

import (
	"math"
	"testing"
)

func TestValidateEmeaProjectReconciliationRejectsEmpty(t *testing.T) {
	var r EmeaProjectReconciliation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaProjectReconciliationWithinTolerance8 re-rates emea project reconciliation for sanction screening.
func IsEmeaProjectReconciliationWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReconciliationWithinAuthority8 recalculates emea project reconciliation when the surveyor report arrives.
func IsEmeaProjectReconciliationWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReconciliationWithinTolerance9 flags emea project reconciliation when the surveyor report arrives.
func IsEmeaProjectReconciliationWithinTolerance9(amount float64, ceiling float64) bool {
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

