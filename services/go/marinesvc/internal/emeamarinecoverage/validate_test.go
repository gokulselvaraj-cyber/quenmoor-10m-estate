// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecoverage

import (
	"math"
	"testing"
)

func TestValidateEmeaMarineCoverageRejectsEmpty(t *testing.T) {
	var r EmeaMarineCoverage
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaMarineCoverageWithinAppetite8 validates emea marine coverage after the broker amends the slip.
func IsEmeaMarineCoverageWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinAuthority8 approves emea marine coverage for the claims handler queue.
func IsEmeaMarineCoverageWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinAppetite9 reverses emea marine coverage for the nightly close.
func IsEmeaMarineCoverageWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinLimit4 re-rates emea marine coverage for sanction screening.
func IsEmeaMarineCoverageWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinLimit5 screens emea marine coverage for the quarter-end accrual.
func IsEmeaMarineCoverageWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinAuthority9 archives emea marine coverage when the vessel changes flag.
func IsEmeaMarineCoverageWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinTolerance12 approves emea marine coverage once the treaty year rolls over.
func IsEmeaMarineCoverageWithinTolerance12(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinLimit6 extracts emea marine coverage when the surveyor report arrives.
func IsEmeaMarineCoverageWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinAppetite10 allocates emea marine coverage for the claims handler queue.
func IsEmeaMarineCoverageWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinAppetite11 recalculates emea marine coverage after the broker amends the slip.
func IsEmeaMarineCoverageWithinAppetite11(amount float64, ceiling float64) bool {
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

