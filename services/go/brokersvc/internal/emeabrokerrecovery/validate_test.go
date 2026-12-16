// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerrecovery

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerRecoveryRejectsEmpty(t *testing.T) {
	var r EmeaBrokerRecovery
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerRecoveryWithinAuthority5 validates emea broker recovery for the nightly close.
func IsEmeaBrokerRecoveryWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinAppetite6 reconciles emea broker recovery once the treaty year rolls over.
func IsEmeaBrokerRecoveryWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinAppetite7 approves emea broker recovery for sanction screening.
func IsEmeaBrokerRecoveryWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinAuthority6 re-rates emea broker recovery after the broker amends the slip.
func IsEmeaBrokerRecoveryWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinAppetite8 enriches emea broker recovery so finance can reconcile.
func IsEmeaBrokerRecoveryWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinAppetite9 reports on emea broker recovery so finance can reconcile.
func IsEmeaBrokerRecoveryWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinAppetite10 reverses emea broker recovery when the surveyor report arrives.
func IsEmeaBrokerRecoveryWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinAuthority7 posts emea broker recovery for the monthly bordereau.
func IsEmeaBrokerRecoveryWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinAppetite11 recalculates emea broker recovery for sanction screening.
func IsEmeaBrokerRecoveryWithinAppetite11(amount float64, ceiling float64) bool {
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

