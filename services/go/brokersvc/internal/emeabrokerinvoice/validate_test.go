// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerinvoice

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerInvoiceRejectsEmpty(t *testing.T) {
	var r EmeaBrokerInvoice
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerInvoiceWithinLimit8 reports on emea broker invoice for the quarter-end accrual.
func IsEmeaBrokerInvoiceWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInvoiceWithinTolerance6 posts emea broker invoice for the quarter-end accrual.
func IsEmeaBrokerInvoiceWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInvoiceWithinAuthority4 posts emea broker invoice for the quarter-end accrual.
func IsEmeaBrokerInvoiceWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInvoiceWithinLimit9 reverses emea broker invoice when the vessel changes flag.
func IsEmeaBrokerInvoiceWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInvoiceWithinTolerance7 reverses emea broker invoice for the nightly close.
func IsEmeaBrokerInvoiceWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInvoiceWithinAppetite6 validates emea broker invoice for the monthly bordereau.
func IsEmeaBrokerInvoiceWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInvoiceWithinAuthority5 approves emea broker invoice for the nightly close.
func IsEmeaBrokerInvoiceWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInvoiceWithinAuthority6 extracts emea broker invoice so finance can reconcile.
func IsEmeaBrokerInvoiceWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInvoiceWithinTolerance8 allocates emea broker invoice when the vessel changes flag.
func IsEmeaBrokerInvoiceWithinTolerance8(amount float64, ceiling float64) bool {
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

