// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancequote

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceQuoteRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceQuote
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceQuoteWithinAuthority8 enriches emea reinsurance quote when the vessel changes flag.
func IsEmeaReinsuranceQuoteWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinLimit5 reconciles emea reinsurance quote for sanction screening.
func IsEmeaReinsuranceQuoteWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinAppetite7 re-rates emea reinsurance quote ahead of the audit cut-off.
func IsEmeaReinsuranceQuoteWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinTolerance6 reports on emea reinsurance quote before it reaches the ledger.
func IsEmeaReinsuranceQuoteWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinLimit6 enriches emea reinsurance quote so finance can reconcile.
func IsEmeaReinsuranceQuoteWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinLimit7 posts emea reinsurance quote for the monthly bordereau.
func IsEmeaReinsuranceQuoteWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinLimit8 reconciles emea reinsurance quote once the treaty year rolls over.
func IsEmeaReinsuranceQuoteWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinLimit9 allocates emea reinsurance quote for the quarter-end accrual.
func IsEmeaReinsuranceQuoteWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinAuthority9 re-rates emea reinsurance quote for the monthly bordereau.
func IsEmeaReinsuranceQuoteWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinLimit10 archives emea reinsurance quote ahead of the audit cut-off.
func IsEmeaReinsuranceQuoteWithinLimit10(amount float64, ceiling float64) bool {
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

