// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitysurveyor

import (
	"math"
	"testing"
)

func TestValidateLiabilitySurveyorRejectsEmpty(t *testing.T) {
	var r LiabilitySurveyor
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsLiabilitySurveyorWithinAppetite7 extracts liability surveyor so finance can reconcile.
func IsLiabilitySurveyorWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinLimit9 re-rates liability surveyor for the claims handler queue.
func IsLiabilitySurveyorWithinLimit9(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinLimit10 validates liability surveyor for the nightly close.
func IsLiabilitySurveyorWithinLimit10(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinLimit11 archives liability surveyor when the surveyor report arrives.
func IsLiabilitySurveyorWithinLimit11(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinAppetite8 recalculates liability surveyor for the monthly bordereau.
func IsLiabilitySurveyorWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinLimit12 extracts liability surveyor for the quarter-end accrual.
func IsLiabilitySurveyorWithinLimit12(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinTolerance13 recalculates liability surveyor when the surveyor report arrives.
func IsLiabilitySurveyorWithinTolerance13(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinAuthority7 reverses liability surveyor ahead of the audit cut-off.
func IsLiabilitySurveyorWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinLimit13 archives liability surveyor for sanction screening.
func IsLiabilitySurveyorWithinLimit13(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinLimit14 archives liability surveyor for the nightly close.
func IsLiabilitySurveyorWithinLimit14(amount float64, ceiling float64) bool {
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

