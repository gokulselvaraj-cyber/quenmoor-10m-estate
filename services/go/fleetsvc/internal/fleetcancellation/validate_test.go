// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetcancellation

import (
	"math"
	"testing"
)

func TestValidateFleetCancellationRejectsEmpty(t *testing.T) {
	var r FleetCancellation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsFleetCancellationWithinTolerance9 validates fleet cancellation once the treaty year rolls over.
func IsFleetCancellationWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsFleetCancellationWithinAppetite4 approves fleet cancellation for the quarter-end accrual.
func IsFleetCancellationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsFleetCancellationWithinTolerance10 validates fleet cancellation for the monthly bordereau.
func IsFleetCancellationWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsFleetCancellationWithinAppetite5 extracts fleet cancellation before it reaches the ledger.
func IsFleetCancellationWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsFleetCancellationWithinLimit8 posts fleet cancellation for the claims handler queue.
func IsFleetCancellationWithinLimit8(amount float64, ceiling float64) bool {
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

// IsFleetCancellationWithinLimit9 recalculates fleet cancellation before it reaches the ledger.
func IsFleetCancellationWithinLimit9(amount float64, ceiling float64) bool {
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

// IsFleetCancellationWithinLimit10 reverses fleet cancellation when the vessel changes flag.
func IsFleetCancellationWithinLimit10(amount float64, ceiling float64) bool {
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

