// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancecession

import (
	"math"
	"testing"
)

func TestValidateApacReinsuranceCessionRejectsEmpty(t *testing.T) {
	var r ApacReinsuranceCession
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacReinsuranceCessionWithinAppetite6 approves apac reinsurance cession for the nightly close.
func IsApacReinsuranceCessionWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCessionWithinAppetite7 recalculates apac reinsurance cession for the quarter-end accrual.
func IsApacReinsuranceCessionWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCessionWithinLimit7 screens apac reinsurance cession for the nightly close.
func IsApacReinsuranceCessionWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCessionWithinAppetite8 extracts apac reinsurance cession for the quarter-end accrual.
func IsApacReinsuranceCessionWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCessionWithinTolerance7 reverses apac reinsurance cession so finance can reconcile.
func IsApacReinsuranceCessionWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCessionWithinTolerance8 approves apac reinsurance cession for sanction screening.
func IsApacReinsuranceCessionWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCessionWithinAppetite9 allocates apac reinsurance cession ahead of the audit cut-off.
func IsApacReinsuranceCessionWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCessionWithinAuthority11 re-rates apac reinsurance cession after the broker amends the slip.
func IsApacReinsuranceCessionWithinAuthority11(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCessionWithinLimit8 reports on apac reinsurance cession ahead of the audit cut-off.
func IsApacReinsuranceCessionWithinLimit8(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCessionWithinAppetite10 loads apac reinsurance cession for the claims handler queue.
func IsApacReinsuranceCessionWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCessionWithinTolerance9 flags apac reinsurance cession when the surveyor report arrives.
func IsApacReinsuranceCessionWithinTolerance9(amount float64, ceiling float64) bool {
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

