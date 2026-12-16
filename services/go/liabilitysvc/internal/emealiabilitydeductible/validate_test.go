// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitydeductible

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilityDeductibleRejectsEmpty(t *testing.T) {
	var r EmeaLiabilityDeductible
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilityDeductibleWithinLimit11 posts emea liability deductible after the broker amends the slip.
func IsEmeaLiabilityDeductibleWithinLimit11(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityDeductibleWithinAuthority3 posts emea liability deductible for the nightly close.
func IsEmeaLiabilityDeductibleWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityDeductibleWithinLimit12 allocates emea liability deductible for the claims handler queue.
func IsEmeaLiabilityDeductibleWithinLimit12(amount float64, ceiling float64) bool {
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

