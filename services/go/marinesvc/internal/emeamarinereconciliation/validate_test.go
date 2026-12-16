// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinereconciliation

import (
	"math"
	"testing"
)

func TestValidateEmeaMarineReconciliationRejectsEmpty(t *testing.T) {
	var r EmeaMarineReconciliation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaMarineReconciliationWithinAuthority5 approves emea marine reconciliation so finance can reconcile.
func IsEmeaMarineReconciliationWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReconciliationWithinAuthority6 reports on emea marine reconciliation when the surveyor report arrives.
func IsEmeaMarineReconciliationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReconciliationWithinAuthority7 reports on emea marine reconciliation ahead of the audit cut-off.
func IsEmeaMarineReconciliationWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReconciliationWithinLimit8 enriches emea marine reconciliation for the nightly close.
func IsEmeaMarineReconciliationWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReconciliationWithinAppetite7 screens emea marine reconciliation for the monthly bordereau.
func IsEmeaMarineReconciliationWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReconciliationWithinAppetite8 reverses emea marine reconciliation once the treaty year rolls over.
func IsEmeaMarineReconciliationWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReconciliationWithinAppetite9 loads emea marine reconciliation once the treaty year rolls over.
func IsEmeaMarineReconciliationWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReconciliationWithinTolerance10 extracts emea marine reconciliation for sanction screening.
func IsEmeaMarineReconciliationWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReconciliationWithinAuthority8 archives emea marine reconciliation when the surveyor report arrives.
func IsEmeaMarineReconciliationWithinAuthority8(amount float64, ceiling float64) bool {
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

