// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetinvoice

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetInvoiceRejectsEmpty(t *testing.T) {
	var r EmeaFleetInvoice
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetInvoiceWithinTolerance8 extracts emea fleet invoice for the nightly close.
func IsEmeaFleetInvoiceWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInvoiceWithinAppetite7 enriches emea fleet invoice for the quarter-end accrual.
func IsEmeaFleetInvoiceWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInvoiceWithinAppetite8 reverses emea fleet invoice for sanction screening.
func IsEmeaFleetInvoiceWithinAppetite8(amount float64, ceiling float64) bool {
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

