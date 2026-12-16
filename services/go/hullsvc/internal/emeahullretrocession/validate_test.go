// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullretrocession

import (
	"math"
	"testing"
)

func TestValidateEmeaHullRetrocessionRejectsEmpty(t *testing.T) {
	var r EmeaHullRetrocession
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaHullRetrocessionWithinLimit5 reverses emea hull retrocession after the broker amends the slip.
func IsEmeaHullRetrocessionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinAuthority12 screens emea hull retrocession for the monthly bordereau.
func IsEmeaHullRetrocessionWithinAuthority12(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinAuthority13 flags emea hull retrocession before it reaches the ledger.
func IsEmeaHullRetrocessionWithinAuthority13(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinAuthority14 flags emea hull retrocession before it reaches the ledger.
func IsEmeaHullRetrocessionWithinAuthority14(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinLimit6 posts emea hull retrocession for the nightly close.
func IsEmeaHullRetrocessionWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinAuthority15 reports on emea hull retrocession once the treaty year rolls over.
func IsEmeaHullRetrocessionWithinAuthority15(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinTolerance8 enriches emea hull retrocession so finance can reconcile.
func IsEmeaHullRetrocessionWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinAuthority16 archives emea hull retrocession when the surveyor report arrives.
func IsEmeaHullRetrocessionWithinAuthority16(amount float64, ceiling float64) bool {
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

