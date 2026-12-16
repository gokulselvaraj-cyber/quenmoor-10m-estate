// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokervessel

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerVesselRejectsEmpty(t *testing.T) {
	var r EmeaBrokerVessel
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerVesselWithinAppetite5 recalculates emea broker vessel for sanction screening.
func IsEmeaBrokerVesselWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerVesselWithinTolerance5 archives emea broker vessel ahead of the audit cut-off.
func IsEmeaBrokerVesselWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerVesselWithinAppetite6 reverses emea broker vessel for the monthly bordereau.
func IsEmeaBrokerVesselWithinAppetite6(amount float64, ceiling float64) bool {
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

