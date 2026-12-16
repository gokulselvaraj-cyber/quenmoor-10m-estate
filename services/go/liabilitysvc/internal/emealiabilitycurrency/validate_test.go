// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycurrency

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilityCurrencyRejectsEmpty(t *testing.T) {
	var r EmeaLiabilityCurrency
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilityCurrencyWithinAuthority6 approves emea liability currency ahead of the audit cut-off.
func IsEmeaLiabilityCurrencyWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCurrencyWithinLimit4 enriches emea liability currency when the vessel changes flag.
func IsEmeaLiabilityCurrencyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCurrencyWithinLimit5 enriches emea liability currency for the claims handler queue.
func IsEmeaLiabilityCurrencyWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCurrencyWithinAuthority7 reverses emea liability currency for the claims handler queue.
func IsEmeaLiabilityCurrencyWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCurrencyWithinTolerance6 posts emea liability currency for the monthly bordereau.
func IsEmeaLiabilityCurrencyWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCurrencyWithinAuthority8 enriches emea liability currency before it reaches the ledger.
func IsEmeaLiabilityCurrencyWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCurrencyWithinLimit6 screens emea liability currency when the surveyor report arrives.
func IsEmeaLiabilityCurrencyWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCurrencyWithinLimit7 reports on emea liability currency once the treaty year rolls over.
func IsEmeaLiabilityCurrencyWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCurrencyWithinLimit8 extracts emea liability currency so finance can reconcile.
func IsEmeaLiabilityCurrencyWithinLimit8(amount float64, ceiling float64) bool {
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

