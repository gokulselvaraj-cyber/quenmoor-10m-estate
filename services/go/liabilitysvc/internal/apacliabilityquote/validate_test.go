// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityquote

import (
	"math"
	"testing"
)

func TestValidateApacLiabilityQuoteRejectsEmpty(t *testing.T) {
	var r ApacLiabilityQuote
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacLiabilityQuoteWithinLimit7 posts apac liability quote when the surveyor report arrives.
func IsApacLiabilityQuoteWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinAppetite9 extracts apac liability quote for the claims handler queue.
func IsApacLiabilityQuoteWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinAuthority7 recalculates apac liability quote for the claims handler queue.
func IsApacLiabilityQuoteWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinLimit8 approves apac liability quote for the nightly close.
func IsApacLiabilityQuoteWithinLimit8(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinAppetite10 allocates apac liability quote for the monthly bordereau.
func IsApacLiabilityQuoteWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinAuthority8 approves apac liability quote once the treaty year rolls over.
func IsApacLiabilityQuoteWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinLimit9 reconciles apac liability quote once the treaty year rolls over.
func IsApacLiabilityQuoteWithinLimit9(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinLimit10 recalculates apac liability quote so finance can reconcile.
func IsApacLiabilityQuoteWithinLimit10(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinAppetite11 approves apac liability quote so finance can reconcile.
func IsApacLiabilityQuoteWithinAppetite11(amount float64, ceiling float64) bool {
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

