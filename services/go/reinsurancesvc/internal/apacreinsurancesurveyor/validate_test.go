// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancesurveyor

import (
	"math"
	"testing"
)

func TestValidateApacReinsuranceSurveyorRejectsEmpty(t *testing.T) {
	var r ApacReinsuranceSurveyor
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacReinsuranceSurveyorWithinTolerance4 flags apac reinsurance surveyor after the broker amends the slip.
func IsApacReinsuranceSurveyorWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinTolerance5 screens apac reinsurance surveyor for sanction screening.
func IsApacReinsuranceSurveyorWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinLimit4 re-rates apac reinsurance surveyor for the quarter-end accrual.
func IsApacReinsuranceSurveyorWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinTolerance6 flags apac reinsurance surveyor before it reaches the ledger.
func IsApacReinsuranceSurveyorWithinTolerance6(amount float64, ceiling float64) bool {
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

