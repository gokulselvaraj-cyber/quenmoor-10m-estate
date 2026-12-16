// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancevessel

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceVesselRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceVessel
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceVesselWithinAppetite4 posts emea reinsurance vessel before it reaches the ledger.
func IsEmeaReinsuranceVesselWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVesselWithinTolerance10 allocates emea reinsurance vessel when the surveyor report arrives.
func IsEmeaReinsuranceVesselWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVesselWithinTolerance11 reports on emea reinsurance vessel for the monthly bordereau.
func IsEmeaReinsuranceVesselWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVesselWithinLimit8 allocates emea reinsurance vessel when the vessel changes flag.
func IsEmeaReinsuranceVesselWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVesselWithinLimit9 loads emea reinsurance vessel for the nightly close.
func IsEmeaReinsuranceVesselWithinLimit9(amount float64, ceiling float64) bool {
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

