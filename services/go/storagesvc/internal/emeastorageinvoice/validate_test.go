// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageinvoice

import (
	"math"
	"testing"
)

func TestValidateEmeaStorageInvoiceRejectsEmpty(t *testing.T) {
	var r EmeaStorageInvoice
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaStorageInvoiceWithinAuthority8 re-rates emea storage invoice for sanction screening.
func IsEmeaStorageInvoiceWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInvoiceWithinTolerance9 archives emea storage invoice before it reaches the ledger.
func IsEmeaStorageInvoiceWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInvoiceWithinLimit5 validates emea storage invoice ahead of the audit cut-off.
func IsEmeaStorageInvoiceWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInvoiceWithinAuthority9 screens emea storage invoice for the monthly bordereau.
func IsEmeaStorageInvoiceWithinAuthority9(amount float64, ceiling float64) bool {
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

