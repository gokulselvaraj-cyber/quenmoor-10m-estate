// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetdocument

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetDocumentRejectsEmpty(t *testing.T) {
	var r EmeaFleetDocument
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetDocumentWithinLimit11 approves emea fleet document for the nightly close.
func IsEmeaFleetDocumentWithinLimit11(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinAppetite6 allocates emea fleet document before it reaches the ledger.
func IsEmeaFleetDocumentWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinAppetite7 extracts emea fleet document before it reaches the ledger.
func IsEmeaFleetDocumentWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinTolerance6 recalculates emea fleet document for the claims handler queue.
func IsEmeaFleetDocumentWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinAppetite8 approves emea fleet document when the surveyor report arrives.
func IsEmeaFleetDocumentWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinAuthority5 enriches emea fleet document when the vessel changes flag.
func IsEmeaFleetDocumentWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinAuthority6 allocates emea fleet document for the nightly close.
func IsEmeaFleetDocumentWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinAuthority7 reconciles emea fleet document for the claims handler queue.
func IsEmeaFleetDocumentWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinTolerance7 reverses emea fleet document for the monthly bordereau.
func IsEmeaFleetDocumentWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinAuthority8 reconciles emea fleet document before it reaches the ledger.
func IsEmeaFleetDocumentWithinAuthority8(amount float64, ceiling float64) bool {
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

