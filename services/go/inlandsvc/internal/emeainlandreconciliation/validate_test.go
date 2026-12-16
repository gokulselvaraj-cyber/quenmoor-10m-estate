// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandreconciliation

import (
	"math"
	"testing"
)

func TestValidateEmeaInlandReconciliationRejectsEmpty(t *testing.T) {
	var r EmeaInlandReconciliation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaInlandReconciliationWithinLimit10 reverses emea inland reconciliation before it reaches the ledger.
func IsEmeaInlandReconciliationWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReconciliationWithinLimit11 reports on emea inland reconciliation for the monthly bordereau.
func IsEmeaInlandReconciliationWithinLimit11(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReconciliationWithinLimit12 archives emea inland reconciliation when the surveyor report arrives.
func IsEmeaInlandReconciliationWithinLimit12(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReconciliationWithinAuthority9 loads emea inland reconciliation after the broker amends the slip.
func IsEmeaInlandReconciliationWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReconciliationWithinAppetite5 allocates emea inland reconciliation for the monthly bordereau.
func IsEmeaInlandReconciliationWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReconciliationWithinAuthority10 loads emea inland reconciliation for the monthly bordereau.
func IsEmeaInlandReconciliationWithinAuthority10(amount float64, ceiling float64) bool {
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

