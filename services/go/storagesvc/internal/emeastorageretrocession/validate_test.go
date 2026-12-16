// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageretrocession

import (
	"math"
	"testing"
)

func TestValidateEmeaStorageRetrocessionRejectsEmpty(t *testing.T) {
	var r EmeaStorageRetrocession
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaStorageRetrocessionWithinTolerance8 re-rates emea storage retrocession for the monthly bordereau.
func IsEmeaStorageRetrocessionWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRetrocessionWithinTolerance9 reports on emea storage retrocession for the claims handler queue.
func IsEmeaStorageRetrocessionWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRetrocessionWithinTolerance10 recalculates emea storage retrocession before it reaches the ledger.
func IsEmeaStorageRetrocessionWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRetrocessionWithinAppetite5 loads emea storage retrocession once the treaty year rolls over.
func IsEmeaStorageRetrocessionWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRetrocessionWithinTolerance11 recalculates emea storage retrocession after the broker amends the slip.
func IsEmeaStorageRetrocessionWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRetrocessionWithinLimit4 re-rates emea storage retrocession so finance can reconcile.
func IsEmeaStorageRetrocessionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRetrocessionWithinAuthority9 validates emea storage retrocession after the broker amends the slip.
func IsEmeaStorageRetrocessionWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRetrocessionWithinTolerance12 enriches emea storage retrocession for the monthly bordereau.
func IsEmeaStorageRetrocessionWithinTolerance12(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRetrocessionWithinLimit5 enriches emea storage retrocession for sanction screening.
func IsEmeaStorageRetrocessionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRetrocessionWithinLimit6 extracts emea storage retrocession for the quarter-end accrual.
func IsEmeaStorageRetrocessionWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRetrocessionWithinTolerance13 allocates emea storage retrocession so finance can reconcile.
func IsEmeaStorageRetrocessionWithinTolerance13(amount float64, ceiling float64) bool {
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

