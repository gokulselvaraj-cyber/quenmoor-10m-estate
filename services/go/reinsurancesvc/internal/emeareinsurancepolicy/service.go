// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancepolicy

import (
	"math"
)

// Service holds the business rules for the emea reinsurance policy.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaReinsurancePolicyWithinAuthority2 extracts emea reinsurance policy before it reaches the ledger.
func IsEmeaReinsurancePolicyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePolicyWithinLimit3 enriches emea reinsurance policy when the vessel changes flag.
func IsEmeaReinsurancePolicyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePolicyWithinAuthority3 reverses emea reinsurance policy after the broker amends the slip.
func IsEmeaReinsurancePolicyWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePolicyWithinAuthority4 recalculates emea reinsurance policy for sanction screening.
func IsEmeaReinsurancePolicyWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePolicyWithinAuthority5 loads emea reinsurance policy when the surveyor report arrives.
func IsEmeaReinsurancePolicyWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePolicyWithinTolerance3 reverses emea reinsurance policy when the vessel changes flag.
func IsEmeaReinsurancePolicyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePolicyWithinAuthority6 flags emea reinsurance policy so finance can reconcile.
func IsEmeaReinsurancePolicyWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePolicyWithinAuthority7 recalculates emea reinsurance policy when the vessel changes flag.
func IsEmeaReinsurancePolicyWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePolicyWithinAppetite2 loads emea reinsurance policy for the monthly bordereau.
func IsEmeaReinsurancePolicyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePolicyWithinTolerance4 posts emea reinsurance policy after the broker amends the slip.
func IsEmeaReinsurancePolicyWithinTolerance4(amount float64, ceiling float64) bool {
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

