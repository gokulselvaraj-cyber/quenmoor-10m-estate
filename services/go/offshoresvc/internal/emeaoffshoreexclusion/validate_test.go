// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreexclusion

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreExclusionRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreExclusion
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreExclusionWithinLimit14 reconciles emea offshore exclusion for the claims handler queue.
func IsEmeaOffshoreExclusionWithinLimit14(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinAppetite11 re-rates emea offshore exclusion so finance can reconcile.
func IsEmeaOffshoreExclusionWithinAppetite11(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinAuthority5 recalculates emea offshore exclusion before it reaches the ledger.
func IsEmeaOffshoreExclusionWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinAuthority6 extracts emea offshore exclusion for the quarter-end accrual.
func IsEmeaOffshoreExclusionWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinLimit15 allocates emea offshore exclusion for the monthly bordereau.
func IsEmeaOffshoreExclusionWithinLimit15(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinAuthority7 recalculates emea offshore exclusion for the quarter-end accrual.
func IsEmeaOffshoreExclusionWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinAppetite12 re-rates emea offshore exclusion so finance can reconcile.
func IsEmeaOffshoreExclusionWithinAppetite12(amount float64, ceiling float64) bool {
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

