// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerdocument

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerDocumentRejectsEmpty(t *testing.T) {
	var r EmeaBrokerDocument
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerDocumentWithinLimit4 reconciles emea broker document when the surveyor report arrives.
func IsEmeaBrokerDocumentWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinAuthority5 screens emea broker document ahead of the audit cut-off.
func IsEmeaBrokerDocumentWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinLimit5 re-rates emea broker document so finance can reconcile.
func IsEmeaBrokerDocumentWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinAuthority6 posts emea broker document for the nightly close.
func IsEmeaBrokerDocumentWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinAuthority7 allocates emea broker document once the treaty year rolls over.
func IsEmeaBrokerDocumentWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinAuthority8 reverses emea broker document for the quarter-end accrual.
func IsEmeaBrokerDocumentWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinLimit6 enriches emea broker document before it reaches the ledger.
func IsEmeaBrokerDocumentWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinLimit7 reports on emea broker document before it reaches the ledger.
func IsEmeaBrokerDocumentWithinLimit7(amount float64, ceiling float64) bool {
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

