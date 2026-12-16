// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecoverage

import (
	"math"
	"testing"
)

func TestValidateEmeaStorageCoverageRejectsEmpty(t *testing.T) {
	var r EmeaStorageCoverage
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaStorageCoverageWithinAuthority11 recalculates emea storage coverage for the claims handler queue.
func IsEmeaStorageCoverageWithinAuthority11(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinTolerance9 reconciles emea storage coverage once the treaty year rolls over.
func IsEmeaStorageCoverageWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinLimit7 reverses emea storage coverage for sanction screening.
func IsEmeaStorageCoverageWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinTolerance10 re-rates emea storage coverage for the claims handler queue.
func IsEmeaStorageCoverageWithinTolerance10(amount float64, ceiling float64) bool {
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

