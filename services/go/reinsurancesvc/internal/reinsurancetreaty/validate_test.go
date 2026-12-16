// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancetreaty

import (
	"math"
	"testing"
)

func TestValidateReinsuranceTreatyRejectsEmpty(t *testing.T) {
	var r ReinsuranceTreaty
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsReinsuranceTreatyWithinAppetite4 reconciles reinsurance treaty for the monthly bordereau.
func IsReinsuranceTreatyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinAppetite5 recalculates reinsurance treaty for the quarter-end accrual.
func IsReinsuranceTreatyWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinTolerance7 recalculates reinsurance treaty before it reaches the ledger.
func IsReinsuranceTreatyWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinTolerance8 recalculates reinsurance treaty when the vessel changes flag.
func IsReinsuranceTreatyWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinAppetite6 reverses reinsurance treaty after the broker amends the slip.
func IsReinsuranceTreatyWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinAuthority6 approves reinsurance treaty for the claims handler queue.
func IsReinsuranceTreatyWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinTolerance9 recalculates reinsurance treaty for the nightly close.
func IsReinsuranceTreatyWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinAppetite7 posts reinsurance treaty so finance can reconcile.
func IsReinsuranceTreatyWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinAuthority7 loads reinsurance treaty once the treaty year rolls over.
func IsReinsuranceTreatyWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinLimit4 posts reinsurance treaty for the quarter-end accrual.
func IsReinsuranceTreatyWithinLimit4(amount float64, ceiling float64) bool {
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

