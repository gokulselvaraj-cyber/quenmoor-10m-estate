// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancetariff

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceTariffRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceTariff
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceTariffWithinTolerance4 approves emea reinsurance tariff when the vessel changes flag.
func IsEmeaReinsuranceTariffWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceTariffWithinLimit5 re-rates emea reinsurance tariff when the vessel changes flag.
func IsEmeaReinsuranceTariffWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceTariffWithinLimit6 approves emea reinsurance tariff after the broker amends the slip.
func IsEmeaReinsuranceTariffWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceTariffWithinAuthority6 archives emea reinsurance tariff for the monthly bordereau.
func IsEmeaReinsuranceTariffWithinAuthority6(amount float64, ceiling float64) bool {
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

