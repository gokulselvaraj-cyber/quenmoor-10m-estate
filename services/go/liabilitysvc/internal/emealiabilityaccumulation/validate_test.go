// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityaccumulation

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilityAccumulationRejectsEmpty(t *testing.T) {
	var r EmeaLiabilityAccumulation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilityAccumulationWithinAuthority4 recalculates emea liability accumulation once the treaty year rolls over.
func IsEmeaLiabilityAccumulationWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAccumulationWithinTolerance9 screens emea liability accumulation for sanction screening.
func IsEmeaLiabilityAccumulationWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAccumulationWithinAppetite8 allocates emea liability accumulation after the broker amends the slip.
func IsEmeaLiabilityAccumulationWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAccumulationWithinAuthority5 recalculates emea liability accumulation before it reaches the ledger.
func IsEmeaLiabilityAccumulationWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAccumulationWithinAuthority6 flags emea liability accumulation before it reaches the ledger.
func IsEmeaLiabilityAccumulationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAccumulationWithinAppetite9 enriches emea liability accumulation after the broker amends the slip.
func IsEmeaLiabilityAccumulationWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAccumulationWithinLimit9 approves emea liability accumulation for the claims handler queue.
func IsEmeaLiabilityAccumulationWithinLimit9(amount float64, ceiling float64) bool {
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

