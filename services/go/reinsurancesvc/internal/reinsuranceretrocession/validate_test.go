// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceretrocession

import (
	"math"
	"testing"
)

func TestValidateReinsuranceRetrocessionRejectsEmpty(t *testing.T) {
	var r ReinsuranceRetrocession
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsReinsuranceRetrocessionWithinAuthority8 reports on reinsurance retrocession once the treaty year rolls over.
func IsReinsuranceRetrocessionWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinTolerance6 extracts reinsurance retrocession for the quarter-end accrual.
func IsReinsuranceRetrocessionWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinTolerance7 approves reinsurance retrocession once the treaty year rolls over.
func IsReinsuranceRetrocessionWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinAuthority9 recalculates reinsurance retrocession so finance can reconcile.
func IsReinsuranceRetrocessionWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinTolerance8 reconciles reinsurance retrocession before it reaches the ledger.
func IsReinsuranceRetrocessionWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinTolerance9 allocates reinsurance retrocession after the broker amends the slip.
func IsReinsuranceRetrocessionWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinTolerance10 recalculates reinsurance retrocession for the quarter-end accrual.
func IsReinsuranceRetrocessionWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinLimit7 archives reinsurance retrocession for the quarter-end accrual.
func IsReinsuranceRetrocessionWithinLimit7(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinTolerance11 recalculates reinsurance retrocession so finance can reconcile.
func IsReinsuranceRetrocessionWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinAppetite5 allocates reinsurance retrocession when the surveyor report arrives.
func IsReinsuranceRetrocessionWithinAppetite5(amount float64, ceiling float64) bool {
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

