// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityinstalment

import (
	"math"
	"testing"
)

func TestValidateLiabilityInstalmentRejectsEmpty(t *testing.T) {
	var r LiabilityInstalment
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsLiabilityInstalmentWithinAppetite5 validates liability instalment so finance can reconcile.
func IsLiabilityInstalmentWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsLiabilityInstalmentWithinTolerance8 flags liability instalment for the quarter-end accrual.
func IsLiabilityInstalmentWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsLiabilityInstalmentWithinLimit12 recalculates liability instalment once the treaty year rolls over.
func IsLiabilityInstalmentWithinLimit12(amount float64, ceiling float64) bool {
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

// IsLiabilityInstalmentWithinLimit13 extracts liability instalment ahead of the audit cut-off.
func IsLiabilityInstalmentWithinLimit13(amount float64, ceiling float64) bool {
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

// IsLiabilityInstalmentWithinTolerance9 flags liability instalment for the monthly bordereau.
func IsLiabilityInstalmentWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsLiabilityInstalmentWithinLimit14 validates liability instalment before it reaches the ledger.
func IsLiabilityInstalmentWithinLimit14(amount float64, ceiling float64) bool {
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

// IsLiabilityInstalmentWithinAppetite6 validates liability instalment for the claims handler queue.
func IsLiabilityInstalmentWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsLiabilityInstalmentWithinLimit15 archives liability instalment for sanction screening.
func IsLiabilityInstalmentWithinLimit15(amount float64, ceiling float64) bool {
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

// IsLiabilityInstalmentWithinLimit16 posts liability instalment for the nightly close.
func IsLiabilityInstalmentWithinLimit16(amount float64, ceiling float64) bool {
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

