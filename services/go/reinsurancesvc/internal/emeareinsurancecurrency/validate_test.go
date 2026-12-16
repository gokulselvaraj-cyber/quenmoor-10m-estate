// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecurrency

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceCurrencyRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceCurrency
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceCurrencyWithinAuthority5 archives emea reinsurance currency before it reaches the ledger.
func IsEmeaReinsuranceCurrencyWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCurrencyWithinAuthority6 extracts emea reinsurance currency for the claims handler queue.
func IsEmeaReinsuranceCurrencyWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCurrencyWithinAppetite6 extracts emea reinsurance currency after the broker amends the slip.
func IsEmeaReinsuranceCurrencyWithinAppetite6(amount float64, ceiling float64) bool {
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

