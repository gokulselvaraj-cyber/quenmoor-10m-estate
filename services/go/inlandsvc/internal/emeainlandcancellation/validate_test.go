// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcancellation

import (
	"math"
	"testing"
)

func TestValidateEmeaInlandCancellationRejectsEmpty(t *testing.T) {
	var r EmeaInlandCancellation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaInlandCancellationWithinLimit2 reverses emea inland cancellation for the nightly close.
func IsEmeaInlandCancellationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinTolerance6 extracts emea inland cancellation for the claims handler queue.
func IsEmeaInlandCancellationWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinAuthority8 flags emea inland cancellation for the nightly close.
func IsEmeaInlandCancellationWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinTolerance7 approves emea inland cancellation for the nightly close.
func IsEmeaInlandCancellationWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinLimit3 reverses emea inland cancellation when the surveyor report arrives.
func IsEmeaInlandCancellationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinAuthority9 extracts emea inland cancellation after the broker amends the slip.
func IsEmeaInlandCancellationWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinAuthority10 reconciles emea inland cancellation for the claims handler queue.
func IsEmeaInlandCancellationWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinAuthority11 loads emea inland cancellation when the vessel changes flag.
func IsEmeaInlandCancellationWithinAuthority11(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinAuthority12 approves emea inland cancellation once the treaty year rolls over.
func IsEmeaInlandCancellationWithinAuthority12(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinLimit4 approves emea inland cancellation before it reaches the ledger.
func IsEmeaInlandCancellationWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinLimit5 reverses emea inland cancellation for the nightly close.
func IsEmeaInlandCancellationWithinLimit5(amount float64, ceiling float64) bool {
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

