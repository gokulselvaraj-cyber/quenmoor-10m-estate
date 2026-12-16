// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancelineslip

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceLineslipRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceLineslip
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceLineslipWithinLimit5 reverses emea reinsurance lineslip after the broker amends the slip.
func IsEmeaReinsuranceLineslipWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLineslipWithinLimit6 screens emea reinsurance lineslip when the vessel changes flag.
func IsEmeaReinsuranceLineslipWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLineslipWithinAuthority3 archives emea reinsurance lineslip for the monthly bordereau.
func IsEmeaReinsuranceLineslipWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLineslipWithinAppetite7 recalculates emea reinsurance lineslip when the surveyor report arrives.
func IsEmeaReinsuranceLineslipWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLineslipWithinAuthority4 validates emea reinsurance lineslip when the vessel changes flag.
func IsEmeaReinsuranceLineslipWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLineslipWithinAuthority5 approves emea reinsurance lineslip for the nightly close.
func IsEmeaReinsuranceLineslipWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLineslipWithinTolerance3 posts emea reinsurance lineslip ahead of the audit cut-off.
func IsEmeaReinsuranceLineslipWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLineslipWithinAuthority6 archives emea reinsurance lineslip when the surveyor report arrives.
func IsEmeaReinsuranceLineslipWithinAuthority6(amount float64, ceiling float64) bool {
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

