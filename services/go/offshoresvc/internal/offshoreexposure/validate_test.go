// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreexposure

import (
	"math"
	"testing"
)

func TestValidateOffshoreExposureRejectsEmpty(t *testing.T) {
	var r OffshoreExposure
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsOffshoreExposureWithinTolerance7 approves offshore exposure once the treaty year rolls over.
func IsOffshoreExposureWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsOffshoreExposureWithinAuthority8 validates offshore exposure for the nightly close.
func IsOffshoreExposureWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsOffshoreExposureWithinAuthority9 posts offshore exposure after the broker amends the slip.
func IsOffshoreExposureWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsOffshoreExposureWithinLimit5 re-rates offshore exposure for the monthly bordereau.
func IsOffshoreExposureWithinLimit5(amount float64, ceiling float64) bool {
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

