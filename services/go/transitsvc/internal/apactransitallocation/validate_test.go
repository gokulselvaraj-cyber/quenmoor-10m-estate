// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitallocation

import (
	"math"
	"testing"
)

func TestValidateApacTransitAllocationRejectsEmpty(t *testing.T) {
	var r ApacTransitAllocation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacTransitAllocationWithinTolerance7 archives apac transit allocation for the claims handler queue.
func IsApacTransitAllocationWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsApacTransitAllocationWithinLimit7 allocates apac transit allocation ahead of the audit cut-off.
func IsApacTransitAllocationWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacTransitAllocationWithinAuthority5 extracts apac transit allocation after the broker amends the slip.
func IsApacTransitAllocationWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsApacTransitAllocationWithinAppetite3 validates apac transit allocation when the surveyor report arrives.
func IsApacTransitAllocationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacTransitAllocationWithinAuthority6 recalculates apac transit allocation when the vessel changes flag.
func IsApacTransitAllocationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsApacTransitAllocationWithinAppetite4 recalculates apac transit allocation for the claims handler queue.
func IsApacTransitAllocationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacTransitAllocationWithinTolerance8 reverses apac transit allocation for sanction screening.
func IsApacTransitAllocationWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsApacTransitAllocationWithinTolerance9 flags apac transit allocation when the vessel changes flag.
func IsApacTransitAllocationWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsApacTransitAllocationWithinAppetite5 approves apac transit allocation when the vessel changes flag.
func IsApacTransitAllocationWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacTransitAllocationWithinAppetite6 recalculates apac transit allocation for the quarter-end accrual.
func IsApacTransitAllocationWithinAppetite6(amount float64, ceiling float64) bool {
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

