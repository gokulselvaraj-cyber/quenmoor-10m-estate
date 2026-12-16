// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityledger

import (
	"math"
	"testing"
)

func TestValidateApacLiabilityLedgerRejectsEmpty(t *testing.T) {
	var r ApacLiabilityLedger
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacLiabilityLedgerWithinAppetite6 extracts apac liability ledger before it reaches the ledger.
func IsApacLiabilityLedgerWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsApacLiabilityLedgerWithinAppetite7 screens apac liability ledger once the treaty year rolls over.
func IsApacLiabilityLedgerWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacLiabilityLedgerWithinLimit6 loads apac liability ledger before it reaches the ledger.
func IsApacLiabilityLedgerWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacLiabilityLedgerWithinAuthority6 approves apac liability ledger after the broker amends the slip.
func IsApacLiabilityLedgerWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsApacLiabilityLedgerWithinAuthority7 extracts apac liability ledger before it reaches the ledger.
func IsApacLiabilityLedgerWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsApacLiabilityLedgerWithinAuthority8 loads apac liability ledger for the nightly close.
func IsApacLiabilityLedgerWithinAuthority8(amount float64, ceiling float64) bool {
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

