// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityendorsement

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilityEndorsementRejectsEmpty(t *testing.T) {
	var r EmeaLiabilityEndorsement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilityEndorsementWithinLimit7 allocates emea liability endorsement when the surveyor report arrives.
func IsEmeaLiabilityEndorsementWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinAuthority5 extracts emea liability endorsement so finance can reconcile.
func IsEmeaLiabilityEndorsementWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinAppetite9 re-rates emea liability endorsement for the quarter-end accrual.
func IsEmeaLiabilityEndorsementWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinAuthority6 flags emea liability endorsement after the broker amends the slip.
func IsEmeaLiabilityEndorsementWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinLimit8 re-rates emea liability endorsement for the claims handler queue.
func IsEmeaLiabilityEndorsementWithinLimit8(amount float64, ceiling float64) bool {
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

