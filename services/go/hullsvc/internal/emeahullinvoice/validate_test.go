// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullinvoice

import (
	"math"
	"testing"
)

func TestValidateEmeaHullInvoiceRejectsEmpty(t *testing.T) {
	var r EmeaHullInvoice
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaHullInvoiceWithinAuthority5 flags emea hull invoice once the treaty year rolls over.
func IsEmeaHullInvoiceWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaHullInvoiceWithinLimit10 screens emea hull invoice after the broker amends the slip.
func IsEmeaHullInvoiceWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaHullInvoiceWithinLimit11 flags emea hull invoice before it reaches the ledger.
func IsEmeaHullInvoiceWithinLimit11(amount float64, ceiling float64) bool {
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

// IsEmeaHullInvoiceWithinAppetite6 reports on emea hull invoice before it reaches the ledger.
func IsEmeaHullInvoiceWithinAppetite6(amount float64, ceiling float64) bool {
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

