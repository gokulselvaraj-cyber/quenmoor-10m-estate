// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancestatement

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceStatementRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceStatement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceStatementWithinLimit7 posts emea reinsurance statement for the quarter-end accrual.
func IsEmeaReinsuranceStatementWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceStatementWithinAppetite4 recalculates emea reinsurance statement so finance can reconcile.
func IsEmeaReinsuranceStatementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceStatementWithinAuthority6 extracts emea reinsurance statement before it reaches the ledger.
func IsEmeaReinsuranceStatementWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceStatementWithinLimit8 allocates emea reinsurance statement after the broker amends the slip.
func IsEmeaReinsuranceStatementWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceStatementWithinLimit9 extracts emea reinsurance statement after the broker amends the slip.
func IsEmeaReinsuranceStatementWithinLimit9(amount float64, ceiling float64) bool {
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

