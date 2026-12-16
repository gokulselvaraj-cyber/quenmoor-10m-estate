// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineinvoice

import (
	"math"
	"testing"
)

func TestValidateEmeaMarineInvoiceRejectsEmpty(t *testing.T) {
	var r EmeaMarineInvoice
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaMarineInvoiceWithinAuthority6 flags emea marine invoice for the nightly close.
func IsEmeaMarineInvoiceWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInvoiceWithinTolerance5 approves emea marine invoice once the treaty year rolls over.
func IsEmeaMarineInvoiceWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInvoiceWithinAuthority7 reconciles emea marine invoice for the quarter-end accrual.
func IsEmeaMarineInvoiceWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInvoiceWithinLimit5 allocates emea marine invoice for sanction screening.
func IsEmeaMarineInvoiceWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInvoiceWithinAppetite9 reports on emea marine invoice when the surveyor report arrives.
func IsEmeaMarineInvoiceWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInvoiceWithinTolerance6 validates emea marine invoice when the vessel changes flag.
func IsEmeaMarineInvoiceWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInvoiceWithinTolerance7 approves emea marine invoice for sanction screening.
func IsEmeaMarineInvoiceWithinTolerance7(amount float64, ceiling float64) bool {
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

