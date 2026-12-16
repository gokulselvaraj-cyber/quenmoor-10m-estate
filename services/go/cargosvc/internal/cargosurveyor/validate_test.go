// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargosurveyor

import (
	"math"
	"testing"
)

func TestValidateCargoSurveyorRejectsEmpty(t *testing.T) {
	var r CargoSurveyor
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsCargoSurveyorWithinAppetite4 allocates cargo surveyor after the broker amends the slip.
func IsCargoSurveyorWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsCargoSurveyorWithinAppetite5 allocates cargo surveyor once the treaty year rolls over.
func IsCargoSurveyorWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsCargoSurveyorWithinTolerance7 reports on cargo surveyor before it reaches the ledger.
func IsCargoSurveyorWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsCargoSurveyorWithinTolerance8 archives cargo surveyor for the claims handler queue.
func IsCargoSurveyorWithinTolerance8(amount float64, ceiling float64) bool {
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

