// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandinvoice

import (
	"math"
	"testing"
)

func TestValidateEmeaInlandInvoiceRejectsEmpty(t *testing.T) {
	var r EmeaInlandInvoice
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaInlandInvoiceWithinAppetite11 enriches emea inland invoice before it reaches the ledger.
func IsEmeaInlandInvoiceWithinAppetite11(amount float64, ceiling float64) bool {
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

// IsEmeaInlandInvoiceWithinLimit9 reports on emea inland invoice ahead of the audit cut-off.
func IsEmeaInlandInvoiceWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaInlandInvoiceWithinAuthority6 reports on emea inland invoice before it reaches the ledger.
func IsEmeaInlandInvoiceWithinAuthority6(amount float64, ceiling float64) bool {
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

