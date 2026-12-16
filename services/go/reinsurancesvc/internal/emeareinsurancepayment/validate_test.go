// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancepayment

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsurancePaymentRejectsEmpty(t *testing.T) {
	var r EmeaReinsurancePayment
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsurancePaymentWithinLimit7 reports on emea reinsurance payment when the vessel changes flag.
func IsEmeaReinsurancePaymentWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePaymentWithinAppetite7 flags emea reinsurance payment so finance can reconcile.
func IsEmeaReinsurancePaymentWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePaymentWithinLimit8 archives emea reinsurance payment for the nightly close.
func IsEmeaReinsurancePaymentWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePaymentWithinAppetite8 reconciles emea reinsurance payment for the claims handler queue.
func IsEmeaReinsurancePaymentWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePaymentWithinAuthority6 reports on emea reinsurance payment after the broker amends the slip.
func IsEmeaReinsurancePaymentWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePaymentWithinLimit9 validates emea reinsurance payment for sanction screening.
func IsEmeaReinsurancePaymentWithinLimit9(amount float64, ceiling float64) bool {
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

