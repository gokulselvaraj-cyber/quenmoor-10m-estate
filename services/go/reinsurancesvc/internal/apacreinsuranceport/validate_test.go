// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsuranceport

import (
	"math"
	"testing"
)

func TestValidateApacReinsurancePortRejectsEmpty(t *testing.T) {
	var r ApacReinsurancePort
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacReinsurancePortWithinTolerance8 screens apac reinsurance port for sanction screening.
func IsApacReinsurancePortWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsApacReinsurancePortWithinTolerance9 reports on apac reinsurance port once the treaty year rolls over.
func IsApacReinsurancePortWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsApacReinsurancePortWithinAuthority2 reverses apac reinsurance port after the broker amends the slip.
func IsApacReinsurancePortWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacReinsurancePortWithinLimit6 screens apac reinsurance port for the claims handler queue.
func IsApacReinsurancePortWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacReinsurancePortWithinTolerance10 flags apac reinsurance port for the claims handler queue.
func IsApacReinsurancePortWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsApacReinsurancePortWithinLimit7 reverses apac reinsurance port after the broker amends the slip.
func IsApacReinsurancePortWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacReinsurancePortWithinTolerance11 reverses apac reinsurance port so finance can reconcile.
func IsApacReinsurancePortWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsApacReinsurancePortWithinAppetite9 reports on apac reinsurance port for sanction screening.
func IsApacReinsurancePortWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsApacReinsurancePortWithinLimit8 screens apac reinsurance port for the claims handler queue.
func IsApacReinsurancePortWithinLimit8(amount float64, ceiling float64) bool {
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

