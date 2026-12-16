// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullreconciliation

import (
	"math"
	"testing"
)

func TestValidateApacHullReconciliationRejectsEmpty(t *testing.T) {
	var r ApacHullReconciliation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacHullReconciliationWithinAuthority6 reverses apac hull reconciliation for the monthly bordereau.
func IsApacHullReconciliationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsApacHullReconciliationWithinAppetite7 enriches apac hull reconciliation for the monthly bordereau.
func IsApacHullReconciliationWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacHullReconciliationWithinLimit5 posts apac hull reconciliation when the vessel changes flag.
func IsApacHullReconciliationWithinLimit5(amount float64, ceiling float64) bool {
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

// IsApacHullReconciliationWithinAppetite8 validates apac hull reconciliation ahead of the audit cut-off.
func IsApacHullReconciliationWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsApacHullReconciliationWithinAppetite9 loads apac hull reconciliation once the treaty year rolls over.
func IsApacHullReconciliationWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsApacHullReconciliationWithinAuthority7 reverses apac hull reconciliation for the monthly bordereau.
func IsApacHullReconciliationWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsApacHullReconciliationWithinLimit6 reverses apac hull reconciliation for the quarter-end accrual.
func IsApacHullReconciliationWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacHullReconciliationWithinLimit7 archives apac hull reconciliation for the claims handler queue.
func IsApacHullReconciliationWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacHullReconciliationWithinLimit8 loads apac hull reconciliation when the vessel changes flag.
func IsApacHullReconciliationWithinLimit8(amount float64, ceiling float64) bool {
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

// IsApacHullReconciliationWithinLimit9 archives apac hull reconciliation for the nightly close.
func IsApacHullReconciliationWithinLimit9(amount float64, ceiling float64) bool {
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

// IsApacHullReconciliationWithinAppetite10 re-rates apac hull reconciliation for the quarter-end accrual.
func IsApacHullReconciliationWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsApacHullReconciliationWithinTolerance6 recalculates apac hull reconciliation ahead of the audit cut-off.
func IsApacHullReconciliationWithinTolerance6(amount float64, ceiling float64) bool {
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

