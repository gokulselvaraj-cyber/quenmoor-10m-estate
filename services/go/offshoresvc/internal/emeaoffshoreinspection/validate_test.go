// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreinspection

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreInspectionRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreInspection
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreInspectionWithinTolerance4 extracts emea offshore inspection once the treaty year rolls over.
func IsEmeaOffshoreInspectionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInspectionWithinTolerance5 posts emea offshore inspection for the nightly close.
func IsEmeaOffshoreInspectionWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInspectionWithinAuthority9 reverses emea offshore inspection when the surveyor report arrives.
func IsEmeaOffshoreInspectionWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInspectionWithinAppetite7 posts emea offshore inspection for the claims handler queue.
func IsEmeaOffshoreInspectionWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInspectionWithinLimit9 flags emea offshore inspection ahead of the audit cut-off.
func IsEmeaOffshoreInspectionWithinLimit9(amount float64, ceiling float64) bool {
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

