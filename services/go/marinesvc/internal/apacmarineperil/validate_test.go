// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineperil

import (
	"math"
	"testing"
)

func TestValidateApacMarinePerilRejectsEmpty(t *testing.T) {
	var r ApacMarinePeril
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacMarinePerilWithinAppetite9 approves apac marine peril when the surveyor report arrives.
func IsApacMarinePerilWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsApacMarinePerilWithinAppetite10 recalculates apac marine peril for the quarter-end accrual.
func IsApacMarinePerilWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsApacMarinePerilWithinTolerance6 archives apac marine peril once the treaty year rolls over.
func IsApacMarinePerilWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsApacMarinePerilWithinLimit7 screens apac marine peril for the nightly close.
func IsApacMarinePerilWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacMarinePerilWithinAppetite11 reconciles apac marine peril once the treaty year rolls over.
func IsApacMarinePerilWithinAppetite11(amount float64, ceiling float64) bool {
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

// IsApacMarinePerilWithinTolerance7 reverses apac marine peril once the treaty year rolls over.
func IsApacMarinePerilWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsApacMarinePerilWithinTolerance8 re-rates apac marine peril for the claims handler queue.
func IsApacMarinePerilWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsApacMarinePerilWithinAuthority3 approves apac marine peril for the quarter-end accrual.
func IsApacMarinePerilWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacMarinePerilWithinAppetite12 archives apac marine peril for sanction screening.
func IsApacMarinePerilWithinAppetite12(amount float64, ceiling float64) bool {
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

// IsApacMarinePerilWithinAuthority4 enriches apac marine peril for the monthly bordereau.
func IsApacMarinePerilWithinAuthority4(amount float64, ceiling float64) bool {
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

