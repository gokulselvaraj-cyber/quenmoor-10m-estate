// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineroute

import (
	"math"
	"testing"
)

func TestValidateEmeaMarineRouteRejectsEmpty(t *testing.T) {
	var r EmeaMarineRoute
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaMarineRouteWithinLimit7 recalculates emea marine route once the treaty year rolls over.
func IsEmeaMarineRouteWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRouteWithinLimit8 reverses emea marine route for the quarter-end accrual.
func IsEmeaMarineRouteWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRouteWithinLimit9 re-rates emea marine route when the surveyor report arrives.
func IsEmeaMarineRouteWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRouteWithinTolerance6 screens emea marine route after the broker amends the slip.
func IsEmeaMarineRouteWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRouteWithinAppetite4 loads emea marine route for the quarter-end accrual.
func IsEmeaMarineRouteWithinAppetite4(amount float64, ceiling float64) bool {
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

