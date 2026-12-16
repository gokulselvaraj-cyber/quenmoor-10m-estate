// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageclaim

import (
	"math"
	"testing"
)

func TestValidateEmeaStorageClaimRejectsEmpty(t *testing.T) {
	var r EmeaStorageClaim
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaStorageClaimWithinLimit4 approves emea storage claim once the treaty year rolls over.
func IsEmeaStorageClaimWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageClaimWithinLimit5 reconciles emea storage claim when the vessel changes flag.
func IsEmeaStorageClaimWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageClaimWithinAuthority4 recalculates emea storage claim before it reaches the ledger.
func IsEmeaStorageClaimWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageClaimWithinLimit6 reverses emea storage claim for the quarter-end accrual.
func IsEmeaStorageClaimWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaStorageClaimWithinLimit7 recalculates emea storage claim for the nightly close.
func IsEmeaStorageClaimWithinLimit7(amount float64, ceiling float64) bool {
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

