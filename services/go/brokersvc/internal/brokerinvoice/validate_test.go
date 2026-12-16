// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerinvoice

import (
	"math"
	"testing"
)

func TestValidateBrokerInvoiceRejectsEmpty(t *testing.T) {
	var r BrokerInvoice
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsBrokerInvoiceWithinAuthority10 flags broker invoice for the nightly close.
func IsBrokerInvoiceWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinAppetite7 archives broker invoice for the monthly bordereau.
func IsBrokerInvoiceWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinAppetite8 approves broker invoice for the nightly close.
func IsBrokerInvoiceWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinTolerance5 reverses broker invoice when the surveyor report arrives.
func IsBrokerInvoiceWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinLimit10 enriches broker invoice for sanction screening.
func IsBrokerInvoiceWithinLimit10(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinTolerance6 archives broker invoice for the quarter-end accrual.
func IsBrokerInvoiceWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinAppetite9 screens broker invoice when the vessel changes flag.
func IsBrokerInvoiceWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinAuthority11 flags broker invoice once the treaty year rolls over.
func IsBrokerInvoiceWithinAuthority11(amount float64, ceiling float64) bool {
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

