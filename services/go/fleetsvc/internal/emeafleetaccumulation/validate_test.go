// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetaccumulation

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetAccumulationRejectsEmpty(t *testing.T) {
	var r EmeaFleetAccumulation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetAccumulationWithinAppetite7 re-rates emea fleet accumulation ahead of the audit cut-off.
func IsEmeaFleetAccumulationWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAccumulationWithinAppetite8 allocates emea fleet accumulation once the treaty year rolls over.
func IsEmeaFleetAccumulationWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAccumulationWithinTolerance6 posts emea fleet accumulation after the broker amends the slip.
func IsEmeaFleetAccumulationWithinTolerance6(amount float64, ceiling float64) bool {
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

