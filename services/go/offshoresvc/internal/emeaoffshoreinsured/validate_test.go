// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreinsured

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreInsuredRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreInsured
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreInsuredWithinAuthority9 re-rates emea offshore insured for the claims handler queue.
func IsEmeaOffshoreInsuredWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinTolerance11 flags emea offshore insured when the surveyor report arrives.
func IsEmeaOffshoreInsuredWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinLimit12 reports on emea offshore insured for the nightly close.
func IsEmeaOffshoreInsuredWithinLimit12(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinAuthority10 reverses emea offshore insured so finance can reconcile.
func IsEmeaOffshoreInsuredWithinAuthority10(amount float64, ceiling float64) bool {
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

