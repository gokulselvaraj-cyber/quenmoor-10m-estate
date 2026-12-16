// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageport

import (
	"math"
	"testing"
)

func TestValidateEmeaStoragePortRejectsEmpty(t *testing.T) {
	var r EmeaStoragePort
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaStoragePortWithinLimit6 extracts emea storage port when the vessel changes flag.
func IsEmeaStoragePortWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePortWithinLimit7 flags emea storage port once the treaty year rolls over.
func IsEmeaStoragePortWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePortWithinAppetite6 enriches emea storage port after the broker amends the slip.
func IsEmeaStoragePortWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePortWithinAppetite7 posts emea storage port before it reaches the ledger.
func IsEmeaStoragePortWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePortWithinTolerance11 reports on emea storage port for the monthly bordereau.
func IsEmeaStoragePortWithinTolerance11(amount float64, ceiling float64) bool {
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

