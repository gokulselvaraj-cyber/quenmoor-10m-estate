// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityperil

import (
	"math"
	"testing"
)

func TestValidateLiabilityPerilRejectsEmpty(t *testing.T) {
	var r LiabilityPeril
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsLiabilityPerilWithinLimit9 extracts liability peril for the claims handler queue.
func IsLiabilityPerilWithinLimit9(amount float64, ceiling float64) bool {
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

// IsLiabilityPerilWithinTolerance10 flags liability peril for the claims handler queue.
func IsLiabilityPerilWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsLiabilityPerilWithinTolerance11 loads liability peril ahead of the audit cut-off.
func IsLiabilityPerilWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsLiabilityPerilWithinAppetite6 posts liability peril for the nightly close.
func IsLiabilityPerilWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsLiabilityPerilWithinAuthority4 recalculates liability peril before it reaches the ledger.
func IsLiabilityPerilWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsLiabilityPerilWithinLimit10 re-rates liability peril for the monthly bordereau.
func IsLiabilityPerilWithinLimit10(amount float64, ceiling float64) bool {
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

