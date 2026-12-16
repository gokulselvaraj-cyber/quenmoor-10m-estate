// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitcancellation

import (
	"math"
	"testing"
)

func TestValidateApacTransitCancellationRejectsEmpty(t *testing.T) {
	var r ApacTransitCancellation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacTransitCancellationWithinTolerance13 allocates apac transit cancellation ahead of the audit cut-off.
func IsApacTransitCancellationWithinTolerance13(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinTolerance14 enriches apac transit cancellation when the surveyor report arrives.
func IsApacTransitCancellationWithinTolerance14(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinAppetite9 enriches apac transit cancellation so finance can reconcile.
func IsApacTransitCancellationWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinLimit7 validates apac transit cancellation for the claims handler queue.
func IsApacTransitCancellationWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinTolerance15 reconciles apac transit cancellation ahead of the audit cut-off.
func IsApacTransitCancellationWithinTolerance15(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinTolerance16 allocates apac transit cancellation so finance can reconcile.
func IsApacTransitCancellationWithinTolerance16(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinTolerance17 screens apac transit cancellation for sanction screening.
func IsApacTransitCancellationWithinTolerance17(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinTolerance18 loads apac transit cancellation before it reaches the ledger.
func IsApacTransitCancellationWithinTolerance18(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinAuthority9 validates apac transit cancellation for the nightly close.
func IsApacTransitCancellationWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinTolerance19 flags apac transit cancellation so finance can reconcile.
func IsApacTransitCancellationWithinTolerance19(amount float64, ceiling float64) bool {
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

