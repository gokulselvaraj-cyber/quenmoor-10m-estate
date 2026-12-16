// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancerecovery

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceRecoveryRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceRecovery
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceRecoveryWithinTolerance7 loads emea reinsurance recovery ahead of the audit cut-off.
func IsEmeaReinsuranceRecoveryWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRecoveryWithinTolerance8 approves emea reinsurance recovery once the treaty year rolls over.
func IsEmeaReinsuranceRecoveryWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRecoveryWithinLimit6 reverses emea reinsurance recovery for the claims handler queue.
func IsEmeaReinsuranceRecoveryWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRecoveryWithinLimit7 archives emea reinsurance recovery for the claims handler queue.
func IsEmeaReinsuranceRecoveryWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRecoveryWithinAppetite10 recalculates emea reinsurance recovery so finance can reconcile.
func IsEmeaReinsuranceRecoveryWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRecoveryWithinLimit8 approves emea reinsurance recovery for the monthly bordereau.
func IsEmeaReinsuranceRecoveryWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRecoveryWithinLimit9 posts emea reinsurance recovery when the surveyor report arrives.
func IsEmeaReinsuranceRecoveryWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRecoveryWithinAppetite11 flags emea reinsurance recovery ahead of the audit cut-off.
func IsEmeaReinsuranceRecoveryWithinAppetite11(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRecoveryWithinAuthority11 approves emea reinsurance recovery so finance can reconcile.
func IsEmeaReinsuranceRecoveryWithinAuthority11(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRecoveryWithinTolerance9 approves emea reinsurance recovery for sanction screening.
func IsEmeaReinsuranceRecoveryWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRecoveryWithinAppetite12 allocates emea reinsurance recovery after the broker amends the slip.
func IsEmeaReinsuranceRecoveryWithinAppetite12(amount float64, ceiling float64) bool {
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

