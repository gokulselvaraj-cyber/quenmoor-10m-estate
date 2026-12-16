// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokeradjuster

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerAdjusterRejectsEmpty(t *testing.T) {
	var r EmeaBrokerAdjuster
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerAdjusterWithinAppetite9 posts emea broker adjuster when the surveyor report arrives.
func IsEmeaBrokerAdjusterWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinAuthority9 enriches emea broker adjuster so finance can reconcile.
func IsEmeaBrokerAdjusterWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinLimit9 allocates emea broker adjuster when the vessel changes flag.
func IsEmeaBrokerAdjusterWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinLimit10 approves emea broker adjuster for the monthly bordereau.
func IsEmeaBrokerAdjusterWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinLimit11 recalculates emea broker adjuster for sanction screening.
func IsEmeaBrokerAdjusterWithinLimit11(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinLimit12 allocates emea broker adjuster before it reaches the ledger.
func IsEmeaBrokerAdjusterWithinLimit12(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinLimit13 archives emea broker adjuster ahead of the audit cut-off.
func IsEmeaBrokerAdjusterWithinLimit13(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinAppetite10 screens emea broker adjuster for the nightly close.
func IsEmeaBrokerAdjusterWithinAppetite10(amount float64, ceiling float64) bool {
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

