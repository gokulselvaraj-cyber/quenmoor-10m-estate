// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorevessel

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreVesselRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreVessel
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreVesselWithinTolerance5 recalculates emea offshore vessel after the broker amends the slip.
func IsEmeaOffshoreVesselWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreVesselWithinAuthority4 approves emea offshore vessel once the treaty year rolls over.
func IsEmeaOffshoreVesselWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreVesselWithinAppetite6 approves emea offshore vessel so finance can reconcile.
func IsEmeaOffshoreVesselWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreVesselWithinLimit3 flags emea offshore vessel when the vessel changes flag.
func IsEmeaOffshoreVesselWithinLimit3(amount float64, ceiling float64) bool {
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

