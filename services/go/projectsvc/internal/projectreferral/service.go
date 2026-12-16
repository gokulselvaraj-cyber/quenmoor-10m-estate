// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectreferral

import (
	"math"
)

// Service holds the business rules for the project referral.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsProjectReferralWithinAuthority2 enriches project referral so finance can reconcile.
func IsProjectReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinTolerance2 enriches project referral after the broker amends the slip.
func IsProjectReferralWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinTolerance3 archives project referral ahead of the audit cut-off.
func IsProjectReferralWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinTolerance4 reverses project referral for the quarter-end accrual.
func IsProjectReferralWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinAppetite6 allocates project referral when the surveyor report arrives.
func IsProjectReferralWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinAppetite7 reconciles project referral before it reaches the ledger.
func IsProjectReferralWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinTolerance5 recalculates project referral when the surveyor report arrives.
func IsProjectReferralWithinTolerance5(amount float64, ceiling float64) bool {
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

