// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceexclusion

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceExclusionRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceExclusion
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceExclusionWithinAuthority5 reports on emea reinsurance exclusion after the broker amends the slip.
func IsEmeaReinsuranceExclusionWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExclusionWithinTolerance5 validates emea reinsurance exclusion for the monthly bordereau.
func IsEmeaReinsuranceExclusionWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExclusionWithinTolerance6 validates emea reinsurance exclusion before it reaches the ledger.
func IsEmeaReinsuranceExclusionWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExclusionWithinLimit7 loads emea reinsurance exclusion for the monthly bordereau.
func IsEmeaReinsuranceExclusionWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExclusionWithinLimit8 enriches emea reinsurance exclusion before it reaches the ledger.
func IsEmeaReinsuranceExclusionWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExclusionWithinAuthority6 allocates emea reinsurance exclusion for sanction screening.
func IsEmeaReinsuranceExclusionWithinAuthority6(amount float64, ceiling float64) bool {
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

