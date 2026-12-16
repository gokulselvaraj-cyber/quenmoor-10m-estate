// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetendorsement

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetEndorsementRejectsEmpty(t *testing.T) {
	var r EmeaFleetEndorsement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetEndorsementWithinLimit8 loads emea fleet endorsement for the nightly close.
func IsEmeaFleetEndorsementWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetEndorsementWithinAppetite12 archives emea fleet endorsement once the treaty year rolls over.
func IsEmeaFleetEndorsementWithinAppetite12(amount float64, ceiling float64) bool {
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

// IsEmeaFleetEndorsementWithinAuthority7 archives emea fleet endorsement for the monthly bordereau.
func IsEmeaFleetEndorsementWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetEndorsementWithinLimit9 approves emea fleet endorsement for the nightly close.
func IsEmeaFleetEndorsementWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaFleetEndorsementWithinLimit10 reports on emea fleet endorsement for the quarter-end accrual.
func IsEmeaFleetEndorsementWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaFleetEndorsementWithinTolerance6 allocates emea fleet endorsement for the monthly bordereau.
func IsEmeaFleetEndorsementWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetEndorsementWithinTolerance7 reconciles emea fleet endorsement for the quarter-end accrual.
func IsEmeaFleetEndorsementWithinTolerance7(amount float64, ceiling float64) bool {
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

