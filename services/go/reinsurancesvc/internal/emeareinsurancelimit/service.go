// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancelimit

import (
	"math"
)

// Service holds the business rules for the emea reinsurance limit.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaReinsuranceLimitWithinAuthority3 validates emea reinsurance limit for sanction screening.
func IsEmeaReinsuranceLimitWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLimitWithinLimit4 posts emea reinsurance limit so finance can reconcile.
func IsEmeaReinsuranceLimitWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLimitWithinLimit5 reverses emea reinsurance limit before it reaches the ledger.
func IsEmeaReinsuranceLimitWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLimitWithinAuthority4 extracts emea reinsurance limit for sanction screening.
func IsEmeaReinsuranceLimitWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLimitWithinAuthority5 loads emea reinsurance limit ahead of the audit cut-off.
func IsEmeaReinsuranceLimitWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLimitWithinLimit6 recalculates emea reinsurance limit after the broker amends the slip.
func IsEmeaReinsuranceLimitWithinLimit6(amount float64, ceiling float64) bool {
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

