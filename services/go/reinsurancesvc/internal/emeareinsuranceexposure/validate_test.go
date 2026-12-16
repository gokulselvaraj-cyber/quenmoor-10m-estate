// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceexposure

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceExposureRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceExposure
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceExposureWithinAppetite5 recalculates emea reinsurance exposure after the broker amends the slip.
func IsEmeaReinsuranceExposureWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExposureWithinTolerance7 allocates emea reinsurance exposure once the treaty year rolls over.
func IsEmeaReinsuranceExposureWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExposureWithinTolerance8 re-rates emea reinsurance exposure when the surveyor report arrives.
func IsEmeaReinsuranceExposureWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExposureWithinLimit8 allocates emea reinsurance exposure before it reaches the ledger.
func IsEmeaReinsuranceExposureWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExposureWithinAppetite6 loads emea reinsurance exposure after the broker amends the slip.
func IsEmeaReinsuranceExposureWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExposureWithinTolerance9 enriches emea reinsurance exposure for the claims handler queue.
func IsEmeaReinsuranceExposureWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExposureWithinTolerance10 reconciles emea reinsurance exposure when the vessel changes flag.
func IsEmeaReinsuranceExposureWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExposureWithinTolerance11 enriches emea reinsurance exposure for the monthly bordereau.
func IsEmeaReinsuranceExposureWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExposureWithinAppetite7 reverses emea reinsurance exposure for the claims handler queue.
func IsEmeaReinsuranceExposureWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExposureWithinLimit9 extracts emea reinsurance exposure when the vessel changes flag.
func IsEmeaReinsuranceExposureWithinLimit9(amount float64, ceiling float64) bool {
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

