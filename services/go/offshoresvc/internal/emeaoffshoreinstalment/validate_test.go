// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreinstalment

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreInstalmentRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreInstalment
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreInstalmentWithinLimit5 re-rates emea offshore instalment ahead of the audit cut-off.
func IsEmeaOffshoreInstalmentWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInstalmentWithinAuthority5 flags emea offshore instalment for the quarter-end accrual.
func IsEmeaOffshoreInstalmentWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInstalmentWithinAuthority6 allocates emea offshore instalment when the vessel changes flag.
func IsEmeaOffshoreInstalmentWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInstalmentWithinTolerance6 re-rates emea offshore instalment for the nightly close.
func IsEmeaOffshoreInstalmentWithinTolerance6(amount float64, ceiling float64) bool {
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

