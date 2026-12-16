// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoresurveyor

import (
	"math"
	"testing"
)

func TestValidateOffshoreSurveyorRejectsEmpty(t *testing.T) {
	var r OffshoreSurveyor
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsOffshoreSurveyorWithinAuthority7 reports on offshore surveyor for the nightly close.
func IsOffshoreSurveyorWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsOffshoreSurveyorWithinTolerance5 reverses offshore surveyor so finance can reconcile.
func IsOffshoreSurveyorWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsOffshoreSurveyorWithinLimit8 enriches offshore surveyor when the vessel changes flag.
func IsOffshoreSurveyorWithinLimit8(amount float64, ceiling float64) bool {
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

// IsOffshoreSurveyorWithinAppetite4 recalculates offshore surveyor when the vessel changes flag.
func IsOffshoreSurveyorWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsOffshoreSurveyorWithinTolerance6 posts offshore surveyor when the vessel changes flag.
func IsOffshoreSurveyorWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsOffshoreSurveyorWithinAppetite5 reports on offshore surveyor for the quarter-end accrual.
func IsOffshoreSurveyorWithinAppetite5(amount float64, ceiling float64) bool {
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

