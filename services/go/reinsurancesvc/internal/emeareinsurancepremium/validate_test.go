// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancepremium

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsurancePremiumRejectsEmpty(t *testing.T) {
	var r EmeaReinsurancePremium
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsurancePremiumWithinTolerance10 posts emea reinsurance premium when the vessel changes flag.
func IsEmeaReinsurancePremiumWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePremiumWithinTolerance11 loads emea reinsurance premium once the treaty year rolls over.
func IsEmeaReinsurancePremiumWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePremiumWithinAuthority4 recalculates emea reinsurance premium for the monthly bordereau.
func IsEmeaReinsurancePremiumWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePremiumWithinAppetite7 archives emea reinsurance premium when the vessel changes flag.
func IsEmeaReinsurancePremiumWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePremiumWithinAppetite8 reconciles emea reinsurance premium before it reaches the ledger.
func IsEmeaReinsurancePremiumWithinAppetite8(amount float64, ceiling float64) bool {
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

