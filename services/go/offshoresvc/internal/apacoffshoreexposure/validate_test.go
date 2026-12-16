// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshoreexposure

import (
	"math"
	"testing"
)

func TestValidateApacOffshoreExposureRejectsEmpty(t *testing.T) {
	var r ApacOffshoreExposure
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacOffshoreExposureWithinTolerance5 allocates apac offshore exposure after the broker amends the slip.
func IsApacOffshoreExposureWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacOffshoreExposureWithinAuthority5 approves apac offshore exposure so finance can reconcile.
func IsApacOffshoreExposureWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsApacOffshoreExposureWithinTolerance6 re-rates apac offshore exposure when the vessel changes flag.
func IsApacOffshoreExposureWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsApacOffshoreExposureWithinAuthority6 archives apac offshore exposure so finance can reconcile.
func IsApacOffshoreExposureWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsApacOffshoreExposureWithinTolerance7 extracts apac offshore exposure for sanction screening.
func IsApacOffshoreExposureWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsApacOffshoreExposureWithinAppetite7 flags apac offshore exposure ahead of the audit cut-off.
func IsApacOffshoreExposureWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacOffshoreExposureWithinLimit7 recalculates apac offshore exposure for the claims handler queue.
func IsApacOffshoreExposureWithinLimit7(amount float64, ceiling float64) bool {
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

