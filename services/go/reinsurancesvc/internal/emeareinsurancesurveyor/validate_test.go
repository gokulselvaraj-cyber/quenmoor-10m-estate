// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancesurveyor

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceSurveyorRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceSurveyor
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceSurveyorWithinLimit6 flags emea reinsurance surveyor for the monthly bordereau.
func IsEmeaReinsuranceSurveyorWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSurveyorWithinAppetite4 loads emea reinsurance surveyor for the claims handler queue.
func IsEmeaReinsuranceSurveyorWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSurveyorWithinAppetite5 reconciles emea reinsurance surveyor so finance can reconcile.
func IsEmeaReinsuranceSurveyorWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSurveyorWithinLimit7 extracts emea reinsurance surveyor when the vessel changes flag.
func IsEmeaReinsuranceSurveyorWithinLimit7(amount float64, ceiling float64) bool {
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

