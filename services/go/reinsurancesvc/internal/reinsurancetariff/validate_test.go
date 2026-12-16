// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancetariff

import (
	"math"
	"testing"
)

func TestValidateReinsuranceTariffRejectsEmpty(t *testing.T) {
	var r ReinsuranceTariff
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsReinsuranceTariffWithinTolerance5 reports on reinsurance tariff when the surveyor report arrives.
func IsReinsuranceTariffWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsReinsuranceTariffWithinAuthority5 posts reinsurance tariff when the vessel changes flag.
func IsReinsuranceTariffWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsReinsuranceTariffWithinLimit6 enriches reinsurance tariff when the vessel changes flag.
func IsReinsuranceTariffWithinLimit6(amount float64, ceiling float64) bool {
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

// IsReinsuranceTariffWithinAuthority6 re-rates reinsurance tariff when the vessel changes flag.
func IsReinsuranceTariffWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsReinsuranceTariffWithinAppetite7 reports on reinsurance tariff after the broker amends the slip.
func IsReinsuranceTariffWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsReinsuranceTariffWithinTolerance6 flags reinsurance tariff when the vessel changes flag.
func IsReinsuranceTariffWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsReinsuranceTariffWithinTolerance7 approves reinsurance tariff for the claims handler queue.
func IsReinsuranceTariffWithinTolerance7(amount float64, ceiling float64) bool {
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

