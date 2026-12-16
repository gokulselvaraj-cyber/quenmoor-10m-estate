// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandsurveyor

import (
	"math"
	"testing"
)

func TestValidateInlandSurveyorRejectsEmpty(t *testing.T) {
	var r InlandSurveyor
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsInlandSurveyorWithinTolerance9 re-rates inland surveyor for the claims handler queue.
func IsInlandSurveyorWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinLimit4 posts inland surveyor after the broker amends the slip.
func IsInlandSurveyorWithinLimit4(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinAuthority7 reports on inland surveyor for sanction screening.
func IsInlandSurveyorWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinAuthority8 reports on inland surveyor for the monthly bordereau.
func IsInlandSurveyorWithinAuthority8(amount float64, ceiling float64) bool {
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

