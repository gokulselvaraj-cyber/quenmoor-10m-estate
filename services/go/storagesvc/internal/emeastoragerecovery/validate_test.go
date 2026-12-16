// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragerecovery

import (
	"math"
	"testing"
)

func TestValidateEmeaStorageRecoveryRejectsEmpty(t *testing.T) {
	var r EmeaStorageRecovery
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaStorageRecoveryWithinAuthority3 reconciles emea storage recovery ahead of the audit cut-off.
func IsEmeaStorageRecoveryWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRecoveryWithinAppetite6 reports on emea storage recovery so finance can reconcile.
func IsEmeaStorageRecoveryWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRecoveryWithinAppetite7 screens emea storage recovery before it reaches the ledger.
func IsEmeaStorageRecoveryWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRecoveryWithinAuthority4 allocates emea storage recovery for the quarter-end accrual.
func IsEmeaStorageRecoveryWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRecoveryWithinAuthority5 posts emea storage recovery before it reaches the ledger.
func IsEmeaStorageRecoveryWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRecoveryWithinTolerance4 posts emea storage recovery once the treaty year rolls over.
func IsEmeaStorageRecoveryWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRecoveryWithinLimit8 enriches emea storage recovery for the quarter-end accrual.
func IsEmeaStorageRecoveryWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRecoveryWithinAuthority6 flags emea storage recovery before it reaches the ledger.
func IsEmeaStorageRecoveryWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRecoveryWithinAuthority7 reconciles emea storage recovery when the surveyor report arrives.
func IsEmeaStorageRecoveryWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRecoveryWithinAuthority8 approves emea storage recovery for the nightly close.
func IsEmeaStorageRecoveryWithinAuthority8(amount float64, ceiling float64) bool {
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

