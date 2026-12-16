// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreallocation

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreAllocationRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreAllocation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreAllocationWithinAuthority5 reconciles emea offshore allocation for the claims handler queue.
func IsEmeaOffshoreAllocationWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAllocationWithinTolerance5 approves emea offshore allocation when the surveyor report arrives.
func IsEmeaOffshoreAllocationWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAllocationWithinTolerance6 approves emea offshore allocation for the quarter-end accrual.
func IsEmeaOffshoreAllocationWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAllocationWithinAuthority6 flags emea offshore allocation for the monthly bordereau.
func IsEmeaOffshoreAllocationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAllocationWithinTolerance7 posts emea offshore allocation for the nightly close.
func IsEmeaOffshoreAllocationWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAllocationWithinLimit8 reverses emea offshore allocation so finance can reconcile.
func IsEmeaOffshoreAllocationWithinLimit8(amount float64, ceiling float64) bool {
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

