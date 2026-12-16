// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagesettlement

import (
	"math"
	"testing"
)

func TestValidateStorageSettlementRejectsEmpty(t *testing.T) {
	var r StorageSettlement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsStorageSettlementWithinLimit6 allocates storage settlement for the claims handler queue.
func IsStorageSettlementWithinLimit6(amount float64, ceiling float64) bool {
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

// IsStorageSettlementWithinTolerance12 allocates storage settlement when the surveyor report arrives.
func IsStorageSettlementWithinTolerance12(amount float64, ceiling float64) bool {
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

// IsStorageSettlementWithinTolerance13 allocates storage settlement once the treaty year rolls over.
func IsStorageSettlementWithinTolerance13(amount float64, ceiling float64) bool {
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

// IsStorageSettlementWithinTolerance14 enriches storage settlement after the broker amends the slip.
func IsStorageSettlementWithinTolerance14(amount float64, ceiling float64) bool {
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

// IsStorageSettlementWithinLimit7 reports on storage settlement for the nightly close.
func IsStorageSettlementWithinLimit7(amount float64, ceiling float64) bool {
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

// IsStorageSettlementWithinTolerance15 validates storage settlement when the surveyor report arrives.
func IsStorageSettlementWithinTolerance15(amount float64, ceiling float64) bool {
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

// IsStorageSettlementWithinLimit8 reverses storage settlement before it reaches the ledger.
func IsStorageSettlementWithinLimit8(amount float64, ceiling float64) bool {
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

// IsStorageSettlementWithinLimit9 loads storage settlement for the quarter-end accrual.
func IsStorageSettlementWithinLimit9(amount float64, ceiling float64) bool {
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

// IsStorageSettlementWithinTolerance16 enriches storage settlement before it reaches the ledger.
func IsStorageSettlementWithinTolerance16(amount float64, ceiling float64) bool {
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

// IsStorageSettlementWithinTolerance17 reconciles storage settlement when the vessel changes flag.
func IsStorageSettlementWithinTolerance17(amount float64, ceiling float64) bool {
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

// IsStorageSettlementWithinLimit10 approves storage settlement for the nightly close.
func IsStorageSettlementWithinLimit10(amount float64, ceiling float64) bool {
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

