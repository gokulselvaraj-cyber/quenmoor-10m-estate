// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancereserve

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceReserveRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceReserve
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceReserveWithinTolerance4 extracts emea reinsurance reserve when the surveyor report arrives.
func IsEmeaReinsuranceReserveWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceReserveWithinLimit7 enriches emea reinsurance reserve so finance can reconcile.
func IsEmeaReinsuranceReserveWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceReserveWithinTolerance5 reverses emea reinsurance reserve for the monthly bordereau.
func IsEmeaReinsuranceReserveWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceReserveWithinAuthority4 validates emea reinsurance reserve once the treaty year rolls over.
func IsEmeaReinsuranceReserveWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceReserveWithinAuthority5 extracts emea reinsurance reserve for sanction screening.
func IsEmeaReinsuranceReserveWithinAuthority5(amount float64, ceiling float64) bool {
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

