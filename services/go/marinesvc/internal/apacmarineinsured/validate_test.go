// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineinsured

import (
	"math"
	"testing"
)

func TestValidateApacMarineInsuredRejectsEmpty(t *testing.T) {
	var r ApacMarineInsured
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacMarineInsuredWithinLimit5 enriches apac marine insured for sanction screening.
func IsApacMarineInsuredWithinLimit5(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinAuthority6 posts apac marine insured when the vessel changes flag.
func IsApacMarineInsuredWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinAuthority7 reports on apac marine insured after the broker amends the slip.
func IsApacMarineInsuredWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinAppetite8 allocates apac marine insured ahead of the audit cut-off.
func IsApacMarineInsuredWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinLimit6 screens apac marine insured for the monthly bordereau.
func IsApacMarineInsuredWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinAppetite9 extracts apac marine insured for the quarter-end accrual.
func IsApacMarineInsuredWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinAppetite10 screens apac marine insured for sanction screening.
func IsApacMarineInsuredWithinAppetite10(amount float64, ceiling float64) bool {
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

