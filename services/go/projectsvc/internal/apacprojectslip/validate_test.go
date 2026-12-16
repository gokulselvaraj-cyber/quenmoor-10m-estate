// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectslip

import (
	"math"
	"testing"
)

func TestValidateApacProjectSlipRejectsEmpty(t *testing.T) {
	var r ApacProjectSlip
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacProjectSlipWithinTolerance5 flags apac project slip for the nightly close.
func IsApacProjectSlipWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacProjectSlipWithinTolerance6 re-rates apac project slip for the quarter-end accrual.
func IsApacProjectSlipWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsApacProjectSlipWithinLimit8 allocates apac project slip once the treaty year rolls over.
func IsApacProjectSlipWithinLimit8(amount float64, ceiling float64) bool {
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

// IsApacProjectSlipWithinLimit9 recalculates apac project slip when the surveyor report arrives.
func IsApacProjectSlipWithinLimit9(amount float64, ceiling float64) bool {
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

// IsApacProjectSlipWithinTolerance7 validates apac project slip ahead of the audit cut-off.
func IsApacProjectSlipWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsApacProjectSlipWithinAppetite13 flags apac project slip for the quarter-end accrual.
func IsApacProjectSlipWithinAppetite13(amount float64, ceiling float64) bool {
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

// IsApacProjectSlipWithinAppetite14 approves apac project slip when the surveyor report arrives.
func IsApacProjectSlipWithinAppetite14(amount float64, ceiling float64) bool {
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

// IsApacProjectSlipWithinAppetite15 validates apac project slip before it reaches the ledger.
func IsApacProjectSlipWithinAppetite15(amount float64, ceiling float64) bool {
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

