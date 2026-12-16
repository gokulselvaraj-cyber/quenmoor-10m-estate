// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoresurveyor

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreSurveyorRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreSurveyor
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreSurveyorWithinAppetite5 enriches emea offshore surveyor ahead of the audit cut-off.
func IsEmeaOffshoreSurveyorWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinAppetite6 recalculates emea offshore surveyor for sanction screening.
func IsEmeaOffshoreSurveyorWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinLimit7 posts emea offshore surveyor when the vessel changes flag.
func IsEmeaOffshoreSurveyorWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinLimit8 posts emea offshore surveyor so finance can reconcile.
func IsEmeaOffshoreSurveyorWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinLimit9 approves emea offshore surveyor once the treaty year rolls over.
func IsEmeaOffshoreSurveyorWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinAppetite7 flags emea offshore surveyor so finance can reconcile.
func IsEmeaOffshoreSurveyorWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinLimit10 enriches emea offshore surveyor when the vessel changes flag.
func IsEmeaOffshoreSurveyorWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinLimit11 loads emea offshore surveyor after the broker amends the slip.
func IsEmeaOffshoreSurveyorWithinLimit11(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinAppetite8 reverses emea offshore surveyor for the quarter-end accrual.
func IsEmeaOffshoreSurveyorWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinAuthority6 re-rates emea offshore surveyor when the vessel changes flag.
func IsEmeaOffshoreSurveyorWithinAuthority6(amount float64, ceiling float64) bool {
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

