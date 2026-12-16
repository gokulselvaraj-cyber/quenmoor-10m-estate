// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceretrocession

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceRetrocessionRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceRetrocession
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceRetrocessionWithinAuthority3 posts emea reinsurance retrocession when the vessel changes flag.
func IsEmeaReinsuranceRetrocessionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRetrocessionWithinTolerance8 loads emea reinsurance retrocession when the surveyor report arrives.
func IsEmeaReinsuranceRetrocessionWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRetrocessionWithinTolerance9 allocates emea reinsurance retrocession after the broker amends the slip.
func IsEmeaReinsuranceRetrocessionWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRetrocessionWithinAppetite5 posts emea reinsurance retrocession for the claims handler queue.
func IsEmeaReinsuranceRetrocessionWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRetrocessionWithinAuthority4 posts emea reinsurance retrocession for the nightly close.
func IsEmeaReinsuranceRetrocessionWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRetrocessionWithinAppetite6 flags emea reinsurance retrocession when the surveyor report arrives.
func IsEmeaReinsuranceRetrocessionWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRetrocessionWithinAppetite7 loads emea reinsurance retrocession when the vessel changes flag.
func IsEmeaReinsuranceRetrocessionWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRetrocessionWithinLimit8 reconciles emea reinsurance retrocession so finance can reconcile.
func IsEmeaReinsuranceRetrocessionWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRetrocessionWithinTolerance10 enriches emea reinsurance retrocession for the monthly bordereau.
func IsEmeaReinsuranceRetrocessionWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRetrocessionWithinTolerance11 recalculates emea reinsurance retrocession once the treaty year rolls over.
func IsEmeaReinsuranceRetrocessionWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRetrocessionWithinLimit9 screens emea reinsurance retrocession when the vessel changes flag.
func IsEmeaReinsuranceRetrocessionWithinLimit9(amount float64, ceiling float64) bool {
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

