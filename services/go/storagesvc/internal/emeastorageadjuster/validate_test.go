// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageadjuster

import (
	"math"
	"testing"
)

func TestValidateEmeaStorageAdjusterRejectsEmpty(t *testing.T) {
	var r EmeaStorageAdjuster
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaStorageAdjusterWithinTolerance3 extracts emea storage adjuster when the surveyor report arrives.
func IsEmeaStorageAdjusterWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinAuthority8 flags emea storage adjuster for the quarter-end accrual.
func IsEmeaStorageAdjusterWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinAuthority9 re-rates emea storage adjuster for sanction screening.
func IsEmeaStorageAdjusterWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinAppetite9 enriches emea storage adjuster when the surveyor report arrives.
func IsEmeaStorageAdjusterWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinLimit5 validates emea storage adjuster ahead of the audit cut-off.
func IsEmeaStorageAdjusterWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinTolerance4 posts emea storage adjuster after the broker amends the slip.
func IsEmeaStorageAdjusterWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinLimit6 recalculates emea storage adjuster ahead of the audit cut-off.
func IsEmeaStorageAdjusterWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinLimit7 reverses emea storage adjuster when the surveyor report arrives.
func IsEmeaStorageAdjusterWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinAuthority10 enriches emea storage adjuster for the claims handler queue.
func IsEmeaStorageAdjusterWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinLimit8 reports on emea storage adjuster ahead of the audit cut-off.
func IsEmeaStorageAdjusterWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinAppetite10 extracts emea storage adjuster when the surveyor report arrives.
func IsEmeaStorageAdjusterWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinTolerance5 re-rates emea storage adjuster for the quarter-end accrual.
func IsEmeaStorageAdjusterWithinTolerance5(amount float64, ceiling float64) bool {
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

