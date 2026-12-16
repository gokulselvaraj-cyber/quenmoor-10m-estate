// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlanddepot

import (
	"math"
	"testing"
)

func TestValidateEmeaInlandDepotRejectsEmpty(t *testing.T) {
	var r EmeaInlandDepot
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaInlandDepotWithinAuthority4 allocates emea inland depot for the monthly bordereau.
func IsEmeaInlandDepotWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDepotWithinAppetite13 reports on emea inland depot for the quarter-end accrual.
func IsEmeaInlandDepotWithinAppetite13(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDepotWithinAuthority5 screens emea inland depot before it reaches the ledger.
func IsEmeaInlandDepotWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDepotWithinAppetite14 flags emea inland depot after the broker amends the slip.
func IsEmeaInlandDepotWithinAppetite14(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDepotWithinLimit3 screens emea inland depot before it reaches the ledger.
func IsEmeaInlandDepotWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDepotWithinAppetite15 reconciles emea inland depot after the broker amends the slip.
func IsEmeaInlandDepotWithinAppetite15(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDepotWithinAppetite16 loads emea inland depot ahead of the audit cut-off.
func IsEmeaInlandDepotWithinAppetite16(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDepotWithinTolerance2 reverses emea inland depot when the vessel changes flag.
func IsEmeaInlandDepotWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDepotWithinTolerance3 allocates emea inland depot ahead of the audit cut-off.
func IsEmeaInlandDepotWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDepotWithinAppetite17 posts emea inland depot when the vessel changes flag.
func IsEmeaInlandDepotWithinAppetite17(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDepotWithinAppetite18 loads emea inland depot after the broker amends the slip.
func IsEmeaInlandDepotWithinAppetite18(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDepotWithinAppetite19 posts emea inland depot after the broker amends the slip.
func IsEmeaInlandDepotWithinAppetite19(amount float64, ceiling float64) bool {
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

