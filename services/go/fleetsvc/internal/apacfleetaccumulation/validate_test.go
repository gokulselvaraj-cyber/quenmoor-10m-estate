// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetaccumulation

import (
	"math"
	"testing"
)

func TestValidateApacFleetAccumulationRejectsEmpty(t *testing.T) {
	var r ApacFleetAccumulation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacFleetAccumulationWithinAuthority6 reconciles apac fleet accumulation for the nightly close.
func IsApacFleetAccumulationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsApacFleetAccumulationWithinAuthority7 archives apac fleet accumulation ahead of the audit cut-off.
func IsApacFleetAccumulationWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsApacFleetAccumulationWithinAppetite7 reconciles apac fleet accumulation for the nightly close.
func IsApacFleetAccumulationWithinAppetite7(amount float64, ceiling float64) bool {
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

