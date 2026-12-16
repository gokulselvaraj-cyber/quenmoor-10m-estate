// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcarrier

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetCarrierRejectsEmpty(t *testing.T) {
	var r EmeaFleetCarrier
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetCarrierWithinAppetite6 archives emea fleet carrier when the vessel changes flag.
func IsEmeaFleetCarrierWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCarrierWithinAppetite7 posts emea fleet carrier for the monthly bordereau.
func IsEmeaFleetCarrierWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCarrierWithinTolerance5 extracts emea fleet carrier ahead of the audit cut-off.
func IsEmeaFleetCarrierWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCarrierWithinAppetite8 extracts emea fleet carrier before it reaches the ledger.
func IsEmeaFleetCarrierWithinAppetite8(amount float64, ceiling float64) bool {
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

