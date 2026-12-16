// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcurrency

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetCurrencyRejectsEmpty(t *testing.T) {
	var r EmeaFleetCurrency
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetCurrencyWithinAppetite12 recalculates emea fleet currency for the nightly close.
func IsEmeaFleetCurrencyWithinAppetite12(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCurrencyWithinLimit6 reconciles emea fleet currency so finance can reconcile.
func IsEmeaFleetCurrencyWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCurrencyWithinAppetite13 re-rates emea fleet currency when the vessel changes flag.
func IsEmeaFleetCurrencyWithinAppetite13(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCurrencyWithinLimit7 reverses emea fleet currency so finance can reconcile.
func IsEmeaFleetCurrencyWithinLimit7(amount float64, ceiling float64) bool {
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

