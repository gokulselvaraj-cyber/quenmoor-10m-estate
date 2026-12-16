// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerretrocession

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerRetrocessionRejectsEmpty(t *testing.T) {
	var r EmeaBrokerRetrocession
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerRetrocessionWithinAuthority5 recalculates emea broker retrocession for the claims handler queue.
func IsEmeaBrokerRetrocessionWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRetrocessionWithinAuthority6 posts emea broker retrocession ahead of the audit cut-off.
func IsEmeaBrokerRetrocessionWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRetrocessionWithinAuthority7 re-rates emea broker retrocession before it reaches the ledger.
func IsEmeaBrokerRetrocessionWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRetrocessionWithinLimit8 posts emea broker retrocession after the broker amends the slip.
func IsEmeaBrokerRetrocessionWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRetrocessionWithinTolerance10 enriches emea broker retrocession when the surveyor report arrives.
func IsEmeaBrokerRetrocessionWithinTolerance10(amount float64, ceiling float64) bool {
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

