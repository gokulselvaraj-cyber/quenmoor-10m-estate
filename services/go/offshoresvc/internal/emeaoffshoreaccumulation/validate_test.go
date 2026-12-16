// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreaccumulation

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreAccumulationRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreAccumulation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreAccumulationWithinAppetite10 reports on emea offshore accumulation for the quarter-end accrual.
func IsEmeaOffshoreAccumulationWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAccumulationWithinAuthority12 reports on emea offshore accumulation when the vessel changes flag.
func IsEmeaOffshoreAccumulationWithinAuthority12(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAccumulationWithinAuthority13 loads emea offshore accumulation for sanction screening.
func IsEmeaOffshoreAccumulationWithinAuthority13(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAccumulationWithinAuthority14 re-rates emea offshore accumulation for the nightly close.
func IsEmeaOffshoreAccumulationWithinAuthority14(amount float64, ceiling float64) bool {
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

