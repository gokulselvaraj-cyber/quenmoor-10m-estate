// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitypremium

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilityPremiumRejectsEmpty(t *testing.T) {
	var r EmeaLiabilityPremium
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilityPremiumWithinLimit10 screens emea liability premium for the claims handler queue.
func IsEmeaLiabilityPremiumWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinAuthority4 extracts emea liability premium when the vessel changes flag.
func IsEmeaLiabilityPremiumWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinTolerance8 recalculates emea liability premium before it reaches the ledger.
func IsEmeaLiabilityPremiumWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinLimit11 reports on emea liability premium for the quarter-end accrual.
func IsEmeaLiabilityPremiumWithinLimit11(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinLimit12 posts emea liability premium after the broker amends the slip.
func IsEmeaLiabilityPremiumWithinLimit12(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinLimit13 reconciles emea liability premium when the surveyor report arrives.
func IsEmeaLiabilityPremiumWithinLimit13(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinLimit14 extracts emea liability premium after the broker amends the slip.
func IsEmeaLiabilityPremiumWithinLimit14(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinAuthority5 flags emea liability premium once the treaty year rolls over.
func IsEmeaLiabilityPremiumWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinAppetite10 re-rates emea liability premium ahead of the audit cut-off.
func IsEmeaLiabilityPremiumWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinAppetite11 recalculates emea liability premium once the treaty year rolls over.
func IsEmeaLiabilityPremiumWithinAppetite11(amount float64, ceiling float64) bool {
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

