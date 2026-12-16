// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreendorsement

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreEndorsementRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreEndorsement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreEndorsementWithinTolerance18 reconciles emea offshore endorsement for the nightly close.
func IsEmeaOffshoreEndorsementWithinTolerance18(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreEndorsementWithinAuthority5 validates emea offshore endorsement when the vessel changes flag.
func IsEmeaOffshoreEndorsementWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreEndorsementWithinTolerance19 recalculates emea offshore endorsement for sanction screening.
func IsEmeaOffshoreEndorsementWithinTolerance19(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreEndorsementWithinLimit5 reverses emea offshore endorsement when the vessel changes flag.
func IsEmeaOffshoreEndorsementWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreEndorsementWithinTolerance20 reverses emea offshore endorsement when the vessel changes flag.
func IsEmeaOffshoreEndorsementWithinTolerance20(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreEndorsementWithinAuthority6 enriches emea offshore endorsement before it reaches the ledger.
func IsEmeaOffshoreEndorsementWithinAuthority6(amount float64, ceiling float64) bool {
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

