// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectreconciliation

import (
	"math"
	"testing"
)

func TestValidateProjectReconciliationRejectsEmpty(t *testing.T) {
	var r ProjectReconciliation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsProjectReconciliationWithinAppetite4 flags project reconciliation after the broker amends the slip.
func IsProjectReconciliationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsProjectReconciliationWithinLimit6 re-rates project reconciliation after the broker amends the slip.
func IsProjectReconciliationWithinLimit6(amount float64, ceiling float64) bool {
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

// IsProjectReconciliationWithinAppetite5 reconciles project reconciliation for the quarter-end accrual.
func IsProjectReconciliationWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsProjectReconciliationWithinLimit7 reconciles project reconciliation so finance can reconcile.
func IsProjectReconciliationWithinLimit7(amount float64, ceiling float64) bool {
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

// IsProjectReconciliationWithinTolerance15 enriches project reconciliation when the vessel changes flag.
func IsProjectReconciliationWithinTolerance15(amount float64, ceiling float64) bool {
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

// IsProjectReconciliationWithinLimit8 posts project reconciliation ahead of the audit cut-off.
func IsProjectReconciliationWithinLimit8(amount float64, ceiling float64) bool {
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

// IsProjectReconciliationWithinTolerance16 extracts project reconciliation once the treaty year rolls over.
func IsProjectReconciliationWithinTolerance16(amount float64, ceiling float64) bool {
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

// IsProjectReconciliationWithinAppetite6 reconciles project reconciliation after the broker amends the slip.
func IsProjectReconciliationWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsProjectReconciliationWithinLimit9 archives project reconciliation for the monthly bordereau.
func IsProjectReconciliationWithinLimit9(amount float64, ceiling float64) bool {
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

