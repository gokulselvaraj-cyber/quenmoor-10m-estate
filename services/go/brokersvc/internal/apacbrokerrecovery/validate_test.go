// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerrecovery

import (
	"math"
	"testing"
)

func TestValidateApacBrokerRecoveryRejectsEmpty(t *testing.T) {
	var r ApacBrokerRecovery
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacBrokerRecoveryWithinTolerance13 screens apac broker recovery when the surveyor report arrives.
func IsApacBrokerRecoveryWithinTolerance13(amount float64, ceiling float64) bool {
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

// IsApacBrokerRecoveryWithinAppetite5 recalculates apac broker recovery for sanction screening.
func IsApacBrokerRecoveryWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacBrokerRecoveryWithinLimit4 approves apac broker recovery for the claims handler queue.
func IsApacBrokerRecoveryWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacBrokerRecoveryWithinAppetite6 extracts apac broker recovery when the vessel changes flag.
func IsApacBrokerRecoveryWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsApacBrokerRecoveryWithinAppetite7 flags apac broker recovery so finance can reconcile.
func IsApacBrokerRecoveryWithinAppetite7(amount float64, ceiling float64) bool {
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

