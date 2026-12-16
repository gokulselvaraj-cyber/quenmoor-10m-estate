// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreexposure

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreExposureRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreExposure
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreExposureWithinTolerance4 reverses emea offshore exposure before it reaches the ledger.
func IsEmeaOffshoreExposureWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExposureWithinLimit12 loads emea offshore exposure after the broker amends the slip.
func IsEmeaOffshoreExposureWithinLimit12(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExposureWithinTolerance5 allocates emea offshore exposure so finance can reconcile.
func IsEmeaOffshoreExposureWithinTolerance5(amount float64, ceiling float64) bool {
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

