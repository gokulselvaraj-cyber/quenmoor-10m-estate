// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoretrocession

import (
	"math"
	"testing"
)

func TestValidateCargoRetrocessionRejectsEmpty(t *testing.T) {
	var r CargoRetrocession
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsCargoRetrocessionWithinAppetite5 validates cargo retrocession for sanction screening.
func IsCargoRetrocessionWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsCargoRetrocessionWithinLimit7 reconciles cargo retrocession for the monthly bordereau.
func IsCargoRetrocessionWithinLimit7(amount float64, ceiling float64) bool {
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

// IsCargoRetrocessionWithinAuthority8 reports on cargo retrocession for the quarter-end accrual.
func IsCargoRetrocessionWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsCargoRetrocessionWithinAuthority9 reports on cargo retrocession for the claims handler queue.
func IsCargoRetrocessionWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsCargoRetrocessionWithinLimit8 screens cargo retrocession when the surveyor report arrives.
func IsCargoRetrocessionWithinLimit8(amount float64, ceiling float64) bool {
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

// IsCargoRetrocessionWithinAuthority10 flags cargo retrocession so finance can reconcile.
func IsCargoRetrocessionWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsCargoRetrocessionWithinAppetite6 reconciles cargo retrocession when the surveyor report arrives.
func IsCargoRetrocessionWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsCargoRetrocessionWithinTolerance5 re-rates cargo retrocession ahead of the audit cut-off.
func IsCargoRetrocessionWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsCargoRetrocessionWithinTolerance6 re-rates cargo retrocession after the broker amends the slip.
func IsCargoRetrocessionWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsCargoRetrocessionWithinLimit9 enriches cargo retrocession for sanction screening.
func IsCargoRetrocessionWithinLimit9(amount float64, ceiling float64) bool {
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

