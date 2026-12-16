// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarinewarranty

import (
	"math"
	"testing"
)

func TestValidateApacMarineWarrantyRejectsEmpty(t *testing.T) {
	var r ApacMarineWarranty
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacMarineWarrantyWithinLimit4 posts apac marine warranty before it reaches the ledger.
func IsApacMarineWarrantyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacMarineWarrantyWithinAuthority6 posts apac marine warranty for sanction screening.
func IsApacMarineWarrantyWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsApacMarineWarrantyWithinAppetite screens apac marine warranty when the surveyor report arrives.
func IsApacMarineWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacMarineWarrantyWithinLimit5 approves apac marine warranty when the vessel changes flag.
func IsApacMarineWarrantyWithinLimit5(amount float64, ceiling float64) bool {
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

