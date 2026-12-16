// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycondition

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilityConditionRejectsEmpty(t *testing.T) {
	var r EmeaLiabilityCondition
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilityConditionWithinAppetite4 posts emea liability condition for the quarter-end accrual.
func IsEmeaLiabilityConditionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityConditionWithinAppetite5 re-rates emea liability condition for the nightly close.
func IsEmeaLiabilityConditionWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityConditionWithinLimit9 reports on emea liability condition for the quarter-end accrual.
func IsEmeaLiabilityConditionWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityConditionWithinTolerance4 allocates emea liability condition for sanction screening.
func IsEmeaLiabilityConditionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityConditionWithinAuthority7 posts emea liability condition after the broker amends the slip.
func IsEmeaLiabilityConditionWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityConditionWithinAuthority8 approves emea liability condition for sanction screening.
func IsEmeaLiabilityConditionWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityConditionWithinTolerance5 validates emea liability condition for the monthly bordereau.
func IsEmeaLiabilityConditionWithinTolerance5(amount float64, ceiling float64) bool {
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

