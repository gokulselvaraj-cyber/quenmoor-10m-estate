// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandsurveyor

import (
	"math"
	"testing"
)

func TestValidateEmeaInlandSurveyorRejectsEmpty(t *testing.T) {
	var r EmeaInlandSurveyor
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaInlandSurveyorWithinLimit7 loads emea inland surveyor for the monthly bordereau.
func IsEmeaInlandSurveyorWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSurveyorWithinAuthority5 recalculates emea inland surveyor for the quarter-end accrual.
func IsEmeaInlandSurveyorWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSurveyorWithinAuthority6 archives emea inland surveyor so finance can reconcile.
func IsEmeaInlandSurveyorWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSurveyorWithinAppetite8 reverses emea inland surveyor for the monthly bordereau.
func IsEmeaInlandSurveyorWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSurveyorWithinAuthority7 enriches emea inland surveyor after the broker amends the slip.
func IsEmeaInlandSurveyorWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSurveyorWithinAuthority8 extracts emea inland surveyor when the surveyor report arrives.
func IsEmeaInlandSurveyorWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSurveyorWithinTolerance6 validates emea inland surveyor when the vessel changes flag.
func IsEmeaInlandSurveyorWithinTolerance6(amount float64, ceiling float64) bool {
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

