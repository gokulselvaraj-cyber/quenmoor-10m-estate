// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetincident

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetIncidentRejectsEmpty(t *testing.T) {
	var r EmeaFleetIncident
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetIncidentWithinAuthority3 approves emea fleet incident once the treaty year rolls over.
func IsEmeaFleetIncidentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetIncidentWithinAuthority4 reports on emea fleet incident when the surveyor report arrives.
func IsEmeaFleetIncidentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetIncidentWithinLimit7 re-rates emea fleet incident for sanction screening.
func IsEmeaFleetIncidentWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetIncidentWithinAppetite9 posts emea fleet incident for the claims handler queue.
func IsEmeaFleetIncidentWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaFleetIncidentWithinTolerance12 posts emea fleet incident for sanction screening.
func IsEmeaFleetIncidentWithinTolerance12(amount float64, ceiling float64) bool {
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

