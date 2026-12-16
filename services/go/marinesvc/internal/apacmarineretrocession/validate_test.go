// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineretrocession

import (
	"math"
	"testing"
)

func TestValidateApacMarineRetrocessionRejectsEmpty(t *testing.T) {
	var r ApacMarineRetrocession
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacMarineRetrocessionWithinAuthority8 loads apac marine retrocession for the quarter-end accrual.
func IsApacMarineRetrocessionWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinLimit7 allocates apac marine retrocession for the quarter-end accrual.
func IsApacMarineRetrocessionWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinTolerance7 archives apac marine retrocession so finance can reconcile.
func IsApacMarineRetrocessionWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinLimit8 reconciles apac marine retrocession when the vessel changes flag.
func IsApacMarineRetrocessionWithinLimit8(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinTolerance8 validates apac marine retrocession when the surveyor report arrives.
func IsApacMarineRetrocessionWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinAuthority9 loads apac marine retrocession when the surveyor report arrives.
func IsApacMarineRetrocessionWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinAppetite7 archives apac marine retrocession when the surveyor report arrives.
func IsApacMarineRetrocessionWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinLimit9 flags apac marine retrocession before it reaches the ledger.
func IsApacMarineRetrocessionWithinLimit9(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinAuthority10 loads apac marine retrocession for the quarter-end accrual.
func IsApacMarineRetrocessionWithinAuthority10(amount float64, ceiling float64) bool {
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

