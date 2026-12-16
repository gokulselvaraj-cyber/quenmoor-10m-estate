// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetretrocession

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetRetrocessionRejectsEmpty(t *testing.T) {
	var r EmeaFleetRetrocession
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetRetrocessionWithinAuthority6 extracts emea fleet retrocession for the nightly close.
func IsEmeaFleetRetrocessionWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRetrocessionWithinLimit8 reverses emea fleet retrocession so finance can reconcile.
func IsEmeaFleetRetrocessionWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRetrocessionWithinAuthority7 re-rates emea fleet retrocession for sanction screening.
func IsEmeaFleetRetrocessionWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRetrocessionWithinAppetite8 reconciles emea fleet retrocession once the treaty year rolls over.
func IsEmeaFleetRetrocessionWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRetrocessionWithinLimit9 recalculates emea fleet retrocession for the quarter-end accrual.
func IsEmeaFleetRetrocessionWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRetrocessionWithinAuthority8 extracts emea fleet retrocession so finance can reconcile.
func IsEmeaFleetRetrocessionWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRetrocessionWithinTolerance8 flags emea fleet retrocession so finance can reconcile.
func IsEmeaFleetRetrocessionWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRetrocessionWithinLimit10 reconciles emea fleet retrocession for the claims handler queue.
func IsEmeaFleetRetrocessionWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRetrocessionWithinTolerance9 loads emea fleet retrocession before it reaches the ledger.
func IsEmeaFleetRetrocessionWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRetrocessionWithinTolerance10 reverses emea fleet retrocession for the nightly close.
func IsEmeaFleetRetrocessionWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRetrocessionWithinAppetite9 reverses emea fleet retrocession after the broker amends the slip.
func IsEmeaFleetRetrocessionWithinAppetite9(amount float64, ceiling float64) bool {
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

