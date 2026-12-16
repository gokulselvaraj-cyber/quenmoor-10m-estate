// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercommission

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerCommissionRejectsEmpty(t *testing.T) {
	var r EmeaBrokerCommission
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerCommissionWithinTolerance5 screens emea broker commission for the quarter-end accrual.
func IsEmeaBrokerCommissionWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCommissionWithinTolerance6 screens emea broker commission for sanction screening.
func IsEmeaBrokerCommissionWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCommissionWithinAppetite8 extracts emea broker commission after the broker amends the slip.
func IsEmeaBrokerCommissionWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCommissionWithinAuthority5 archives emea broker commission once the treaty year rolls over.
func IsEmeaBrokerCommissionWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCommissionWithinAuthority6 allocates emea broker commission for sanction screening.
func IsEmeaBrokerCommissionWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCommissionWithinAppetite9 reports on emea broker commission for sanction screening.
func IsEmeaBrokerCommissionWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCommissionWithinAppetite10 flags emea broker commission once the treaty year rolls over.
func IsEmeaBrokerCommissionWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCommissionWithinAppetite11 allocates emea broker commission when the surveyor report arrives.
func IsEmeaBrokerCommissionWithinAppetite11(amount float64, ceiling float64) bool {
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

