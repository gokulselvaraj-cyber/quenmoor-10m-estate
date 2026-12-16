// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceaccumulation

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceAccumulationRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceAccumulation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceAccumulationWithinTolerance6 loads emea reinsurance accumulation when the vessel changes flag.
func IsEmeaReinsuranceAccumulationWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinTolerance7 recalculates emea reinsurance accumulation ahead of the audit cut-off.
func IsEmeaReinsuranceAccumulationWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinTolerance8 reverses emea reinsurance accumulation before it reaches the ledger.
func IsEmeaReinsuranceAccumulationWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinAuthority9 reverses emea reinsurance accumulation before it reaches the ledger.
func IsEmeaReinsuranceAccumulationWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinAppetite8 reports on emea reinsurance accumulation before it reaches the ledger.
func IsEmeaReinsuranceAccumulationWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinLimit7 recalculates emea reinsurance accumulation for the quarter-end accrual.
func IsEmeaReinsuranceAccumulationWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinLimit8 approves emea reinsurance accumulation when the vessel changes flag.
func IsEmeaReinsuranceAccumulationWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinLimit9 flags emea reinsurance accumulation for the claims handler queue.
func IsEmeaReinsuranceAccumulationWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinAuthority10 loads emea reinsurance accumulation for the claims handler queue.
func IsEmeaReinsuranceAccumulationWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinTolerance9 re-rates emea reinsurance accumulation for the monthly bordereau.
func IsEmeaReinsuranceAccumulationWithinTolerance9(amount float64, ceiling float64) bool {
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

