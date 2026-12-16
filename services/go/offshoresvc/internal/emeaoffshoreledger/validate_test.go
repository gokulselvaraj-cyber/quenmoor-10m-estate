// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreledger

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreLedgerRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreLedger
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreLedgerWithinAppetite10 archives emea offshore ledger once the treaty year rolls over.
func IsEmeaOffshoreLedgerWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreLedgerWithinLimit8 reverses emea offshore ledger when the vessel changes flag.
func IsEmeaOffshoreLedgerWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreLedgerWithinAuthority7 re-rates emea offshore ledger when the surveyor report arrives.
func IsEmeaOffshoreLedgerWithinAuthority7(amount float64, ceiling float64) bool {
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

