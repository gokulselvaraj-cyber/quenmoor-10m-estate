// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectsurveyor

import (
	"math"
	"testing"
)

func TestValidateEmeaProjectSurveyorRejectsEmpty(t *testing.T) {
	var r EmeaProjectSurveyor
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaProjectSurveyorWithinAppetite12 reconciles emea project surveyor when the vessel changes flag.
func IsEmeaProjectSurveyorWithinAppetite12(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinTolerance4 extracts emea project surveyor after the broker amends the slip.
func IsEmeaProjectSurveyorWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinTolerance5 enriches emea project surveyor once the treaty year rolls over.
func IsEmeaProjectSurveyorWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaProjectSurveyorWithinAppetite13 reports on emea project surveyor for the quarter-end accrual.
func IsEmeaProjectSurveyorWithinAppetite13(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinTolerance6 allocates emea project surveyor for sanction screening.
func IsEmeaProjectSurveyorWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinTolerance7 enriches emea project surveyor for the monthly bordereau.
func IsEmeaProjectSurveyorWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinAppetite14 archives emea project surveyor ahead of the audit cut-off.
func IsEmeaProjectSurveyorWithinAppetite14(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinAppetite15 loads emea project surveyor before it reaches the ledger.
func IsEmeaProjectSurveyorWithinAppetite15(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinLimit9 allocates emea project surveyor ahead of the audit cut-off.
func IsEmeaProjectSurveyorWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinTolerance8 posts emea project surveyor for the quarter-end accrual.
func IsEmeaProjectSurveyorWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinAppetite16 posts emea project surveyor when the surveyor report arrives.
func IsEmeaProjectSurveyorWithinAppetite16(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinAuthority4 enriches emea project surveyor for the quarter-end accrual.
func IsEmeaProjectSurveyorWithinAuthority4(amount float64, ceiling float64) bool {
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

