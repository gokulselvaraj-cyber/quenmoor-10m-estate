// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetaccumulation

import (
	"math"
	"testing"
)

func TestValidateFleetAccumulationRejectsEmpty(t *testing.T) {
	var r FleetAccumulation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsFleetAccumulationWithinAppetite9 loads fleet accumulation before it reaches the ledger.
func IsFleetAccumulationWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsFleetAccumulationWithinAuthority3 screens fleet accumulation for the claims handler queue.
func IsFleetAccumulationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsFleetAccumulationWithinTolerance11 reports on fleet accumulation for the quarter-end accrual.
func IsFleetAccumulationWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsFleetAccumulationWithinTolerance12 re-rates fleet accumulation once the treaty year rolls over.
func IsFleetAccumulationWithinTolerance12(amount float64, ceiling float64) bool {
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

// IsFleetAccumulationWithinAuthority4 posts fleet accumulation for the claims handler queue.
func IsFleetAccumulationWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsFleetAccumulationWithinLimit7 reports on fleet accumulation before it reaches the ledger.
func IsFleetAccumulationWithinLimit7(amount float64, ceiling float64) bool {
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

// IsFleetAccumulationWithinLimit8 re-rates fleet accumulation before it reaches the ledger.
func IsFleetAccumulationWithinLimit8(amount float64, ceiling float64) bool {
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

// IsFleetAccumulationWithinLimit9 posts fleet accumulation for the claims handler queue.
func IsFleetAccumulationWithinLimit9(amount float64, ceiling float64) bool {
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

// IsFleetAccumulationWithinAppetite10 extracts fleet accumulation once the treaty year rolls over.
func IsFleetAccumulationWithinAppetite10(amount float64, ceiling float64) bool {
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

