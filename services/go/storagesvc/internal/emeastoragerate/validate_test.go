// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragerate

import (
	"math"
	"testing"
)

func TestValidateEmeaStorageRateRejectsEmpty(t *testing.T) {
	var r EmeaStorageRate
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaStorageRateWithinLimit7 loads emea storage rate when the vessel changes flag.
func IsEmeaStorageRateWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRateWithinAuthority8 re-rates emea storage rate for the nightly close.
func IsEmeaStorageRateWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRateWithinTolerance14 posts emea storage rate for the monthly bordereau.
func IsEmeaStorageRateWithinTolerance14(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRateWithinAppetite10 allocates emea storage rate so finance can reconcile.
func IsEmeaStorageRateWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRateWithinLimit8 allocates emea storage rate for the quarter-end accrual.
func IsEmeaStorageRateWithinLimit8(amount float64, ceiling float64) bool {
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

