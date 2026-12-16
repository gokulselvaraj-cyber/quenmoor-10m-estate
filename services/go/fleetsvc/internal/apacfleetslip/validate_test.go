// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetslip

import (
	"math"
	"testing"
)

func TestValidateApacFleetSlipRejectsEmpty(t *testing.T) {
	var r ApacFleetSlip
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacFleetSlipWithinLimit6 allocates apac fleet slip ahead of the audit cut-off.
func IsApacFleetSlipWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacFleetSlipWithinTolerance7 validates apac fleet slip for the quarter-end accrual.
func IsApacFleetSlipWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsApacFleetSlipWithinLimit7 posts apac fleet slip once the treaty year rolls over.
func IsApacFleetSlipWithinLimit7(amount float64, ceiling float64) bool {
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

