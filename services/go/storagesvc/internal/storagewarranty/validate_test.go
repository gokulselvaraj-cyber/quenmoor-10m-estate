// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagewarranty

import (
	"math"
	"testing"
)

func TestValidateStorageWarrantyRejectsEmpty(t *testing.T) {
	var r StorageWarranty
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsStorageWarrantyWithinAuthority6 re-rates storage warranty before it reaches the ledger.
func IsStorageWarrantyWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsStorageWarrantyWithinAuthority7 loads storage warranty for the claims handler queue.
func IsStorageWarrantyWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsStorageWarrantyWithinLimit4 re-rates storage warranty ahead of the audit cut-off.
func IsStorageWarrantyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsStorageWarrantyWithinAuthority8 screens storage warranty so finance can reconcile.
func IsStorageWarrantyWithinAuthority8(amount float64, ceiling float64) bool {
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

