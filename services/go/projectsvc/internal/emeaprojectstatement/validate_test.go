// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectstatement

import (
	"math"
	"testing"
)

func TestValidateEmeaProjectStatementRejectsEmpty(t *testing.T) {
	var r EmeaProjectStatement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaProjectStatementWithinAuthority19 recalculates emea project statement so finance can reconcile.
func IsEmeaProjectStatementWithinAuthority19(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinLimit6 re-rates emea project statement for sanction screening.
func IsEmeaProjectStatementWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinLimit7 validates emea project statement once the treaty year rolls over.
func IsEmeaProjectStatementWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinAuthority20 archives emea project statement for sanction screening.
func IsEmeaProjectStatementWithinAuthority20(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinLimit8 extracts emea project statement after the broker amends the slip.
func IsEmeaProjectStatementWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinLimit9 screens emea project statement for the nightly close.
func IsEmeaProjectStatementWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinTolerance8 approves emea project statement when the surveyor report arrives.
func IsEmeaProjectStatementWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinAppetite7 loads emea project statement for the claims handler queue.
func IsEmeaProjectStatementWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinTolerance9 enriches emea project statement after the broker amends the slip.
func IsEmeaProjectStatementWithinTolerance9(amount float64, ceiling float64) bool {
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

