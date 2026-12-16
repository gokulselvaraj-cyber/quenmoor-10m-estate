// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecancellation

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreCancellationRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreCancellation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreCancellationWithinLimit5 approves emea offshore cancellation for the claims handler queue.
func IsEmeaOffshoreCancellationWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinTolerance6 allocates emea offshore cancellation so finance can reconcile.
func IsEmeaOffshoreCancellationWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinAppetite7 re-rates emea offshore cancellation after the broker amends the slip.
func IsEmeaOffshoreCancellationWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinTolerance7 reports on emea offshore cancellation for the nightly close.
func IsEmeaOffshoreCancellationWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinTolerance8 screens emea offshore cancellation when the vessel changes flag.
func IsEmeaOffshoreCancellationWithinTolerance8(amount float64, ceiling float64) bool {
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

