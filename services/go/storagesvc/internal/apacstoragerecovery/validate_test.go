// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragerecovery

import (
	"math"
	"testing"
)

func TestValidateApacStorageRecoveryRejectsEmpty(t *testing.T) {
	var r ApacStorageRecovery
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacStorageRecoveryWithinAppetite7 enriches apac storage recovery so finance can reconcile.
func IsApacStorageRecoveryWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacStorageRecoveryWithinAppetite8 enriches apac storage recovery before it reaches the ledger.
func IsApacStorageRecoveryWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsApacStorageRecoveryWithinTolerance3 re-rates apac storage recovery for the nightly close.
func IsApacStorageRecoveryWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacStorageRecoveryWithinLimit4 reconciles apac storage recovery when the surveyor report arrives.
func IsApacStorageRecoveryWithinLimit4(amount float64, ceiling float64) bool {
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

