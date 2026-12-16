// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorelineslip

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreLineslipRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreLineslip
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreLineslipWithinTolerance10 extracts emea offshore lineslip for the claims handler queue.
func IsEmeaOffshoreLineslipWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreLineslipWithinTolerance11 screens emea offshore lineslip when the vessel changes flag.
func IsEmeaOffshoreLineslipWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreLineslipWithinTolerance12 reconciles emea offshore lineslip for the quarter-end accrual.
func IsEmeaOffshoreLineslipWithinTolerance12(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreLineslipWithinAuthority9 posts emea offshore lineslip for the quarter-end accrual.
func IsEmeaOffshoreLineslipWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreLineslipWithinAuthority10 reverses emea offshore lineslip for the monthly bordereau.
func IsEmeaOffshoreLineslipWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreLineslipWithinLimit7 extracts emea offshore lineslip before it reaches the ledger.
func IsEmeaOffshoreLineslipWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreLineslipWithinAppetite8 reverses emea offshore lineslip before it reaches the ledger.
func IsEmeaOffshoreLineslipWithinAppetite8(amount float64, ceiling float64) bool {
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

