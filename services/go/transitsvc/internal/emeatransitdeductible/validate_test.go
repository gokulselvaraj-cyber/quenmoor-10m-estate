// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitdeductible

import (
	"math"
	"testing"
)

func TestValidateEmeaTransitDeductibleRejectsEmpty(t *testing.T) {
	var r EmeaTransitDeductible
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaTransitDeductibleWithinLimit8 archives emea transit deductible after the broker amends the slip.
func IsEmeaTransitDeductibleWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDeductibleWithinAppetite5 recalculates emea transit deductible when the surveyor report arrives.
func IsEmeaTransitDeductibleWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDeductibleWithinLimit9 flags emea transit deductible after the broker amends the slip.
func IsEmeaTransitDeductibleWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDeductibleWithinAuthority7 approves emea transit deductible for sanction screening.
func IsEmeaTransitDeductibleWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDeductibleWithinTolerance8 flags emea transit deductible for sanction screening.
func IsEmeaTransitDeductibleWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDeductibleWithinAppetite6 approves emea transit deductible for the quarter-end accrual.
func IsEmeaTransitDeductibleWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDeductibleWithinLimit10 validates emea transit deductible for the claims handler queue.
func IsEmeaTransitDeductibleWithinLimit10(amount float64, ceiling float64) bool {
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

