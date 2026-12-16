// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceledger

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceLedgerRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceLedger
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceLedgerWithinTolerance4 extracts emea reinsurance ledger for the quarter-end accrual.
func IsEmeaReinsuranceLedgerWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinAuthority7 validates emea reinsurance ledger once the treaty year rolls over.
func IsEmeaReinsuranceLedgerWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinAuthority8 reconciles emea reinsurance ledger ahead of the audit cut-off.
func IsEmeaReinsuranceLedgerWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinTolerance5 posts emea reinsurance ledger for the claims handler queue.
func IsEmeaReinsuranceLedgerWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinAppetite8 re-rates emea reinsurance ledger so finance can reconcile.
func IsEmeaReinsuranceLedgerWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinTolerance6 reports on emea reinsurance ledger for the monthly bordereau.
func IsEmeaReinsuranceLedgerWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinLimit9 extracts emea reinsurance ledger when the surveyor report arrives.
func IsEmeaReinsuranceLedgerWithinLimit9(amount float64, ceiling float64) bool {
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

