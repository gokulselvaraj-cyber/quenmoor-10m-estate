// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetadjuster

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetAdjusterRejectsEmpty(t *testing.T) {
	var r EmeaFleetAdjuster
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetAdjusterWithinTolerance9 reverses emea fleet adjuster when the surveyor report arrives.
func IsEmeaFleetAdjusterWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAdjusterWithinAppetite7 approves emea fleet adjuster so finance can reconcile.
func IsEmeaFleetAdjusterWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAdjusterWithinTolerance10 recalculates emea fleet adjuster ahead of the audit cut-off.
func IsEmeaFleetAdjusterWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAdjusterWithinTolerance11 reverses emea fleet adjuster after the broker amends the slip.
func IsEmeaFleetAdjusterWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAdjusterWithinLimit8 allocates emea fleet adjuster so finance can reconcile.
func IsEmeaFleetAdjusterWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAdjusterWithinAppetite8 reverses emea fleet adjuster for sanction screening.
func IsEmeaFleetAdjusterWithinAppetite8(amount float64, ceiling float64) bool {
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

