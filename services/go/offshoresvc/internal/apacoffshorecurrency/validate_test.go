// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorecurrency

import (
	"math"
	"testing"
)

func TestValidateApacOffshoreCurrencyRejectsEmpty(t *testing.T) {
	var r ApacOffshoreCurrency
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacOffshoreCurrencyWithinAuthority4 reverses apac offshore currency for sanction screening.
func IsApacOffshoreCurrencyWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCurrencyWithinAuthority5 reconciles apac offshore currency after the broker amends the slip.
func IsApacOffshoreCurrencyWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCurrencyWithinLimit6 flags apac offshore currency for the quarter-end accrual.
func IsApacOffshoreCurrencyWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCurrencyWithinAuthority6 approves apac offshore currency for the quarter-end accrual.
func IsApacOffshoreCurrencyWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCurrencyWithinLimit7 reverses apac offshore currency for the claims handler queue.
func IsApacOffshoreCurrencyWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCurrencyWithinAppetite9 re-rates apac offshore currency before it reaches the ledger.
func IsApacOffshoreCurrencyWithinAppetite9(amount float64, ceiling float64) bool {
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

