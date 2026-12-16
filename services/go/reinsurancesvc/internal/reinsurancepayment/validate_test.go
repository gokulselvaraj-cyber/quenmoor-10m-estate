// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancepayment

import (
	"math"
	"testing"
)

func TestValidateReinsurancePaymentRejectsEmpty(t *testing.T) {
	var r ReinsurancePayment
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsReinsurancePaymentWithinAuthority6 allocates reinsurance payment for sanction screening.
func IsReinsurancePaymentWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsReinsurancePaymentWithinAuthority7 reconciles reinsurance payment after the broker amends the slip.
func IsReinsurancePaymentWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsReinsurancePaymentWithinAppetite7 reverses reinsurance payment for sanction screening.
func IsReinsurancePaymentWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsReinsurancePaymentWithinAuthority8 allocates reinsurance payment ahead of the audit cut-off.
func IsReinsurancePaymentWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsReinsurancePaymentWithinLimit7 re-rates reinsurance payment for the quarter-end accrual.
func IsReinsurancePaymentWithinLimit7(amount float64, ceiling float64) bool {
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

// IsReinsurancePaymentWithinAppetite8 screens reinsurance payment ahead of the audit cut-off.
func IsReinsurancePaymentWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsReinsurancePaymentWithinLimit8 extracts reinsurance payment after the broker amends the slip.
func IsReinsurancePaymentWithinLimit8(amount float64, ceiling float64) bool {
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

// IsReinsurancePaymentWithinLimit9 enriches reinsurance payment for the quarter-end accrual.
func IsReinsurancePaymentWithinLimit9(amount float64, ceiling float64) bool {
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

// IsReinsurancePaymentWithinAuthority9 archives reinsurance payment for sanction screening.
func IsReinsurancePaymentWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsReinsurancePaymentWithinTolerance8 validates reinsurance payment when the surveyor report arrives.
func IsReinsurancePaymentWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsReinsurancePaymentWithinLimit10 validates reinsurance payment after the broker amends the slip.
func IsReinsurancePaymentWithinLimit10(amount float64, ceiling float64) bool {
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

