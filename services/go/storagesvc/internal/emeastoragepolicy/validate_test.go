// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragepolicy

import (
	"math"
	"testing"
)

func TestValidateEmeaStoragePolicyRejectsEmpty(t *testing.T) {
	var r EmeaStoragePolicy
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaStoragePolicyWithinAuthority5 flags emea storage policy ahead of the audit cut-off.
func IsEmeaStoragePolicyWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePolicyWithinAuthority6 posts emea storage policy for the quarter-end accrual.
func IsEmeaStoragePolicyWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePolicyWithinAppetite6 enriches emea storage policy for sanction screening.
func IsEmeaStoragePolicyWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePolicyWithinAuthority7 extracts emea storage policy after the broker amends the slip.
func IsEmeaStoragePolicyWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePolicyWithinAppetite7 flags emea storage policy ahead of the audit cut-off.
func IsEmeaStoragePolicyWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePolicyWithinTolerance9 reverses emea storage policy once the treaty year rolls over.
func IsEmeaStoragePolicyWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePolicyWithinAuthority8 validates emea storage policy when the surveyor report arrives.
func IsEmeaStoragePolicyWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePolicyWithinLimit5 posts emea storage policy once the treaty year rolls over.
func IsEmeaStoragePolicyWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePolicyWithinAppetite8 archives emea storage policy ahead of the audit cut-off.
func IsEmeaStoragePolicyWithinAppetite8(amount float64, ceiling float64) bool {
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

