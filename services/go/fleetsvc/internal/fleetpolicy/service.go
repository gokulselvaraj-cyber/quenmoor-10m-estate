// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetpolicy

import (
	"math"
)

// Service holds the business rules for the fleet policy.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsFleetPolicyWithinAppetite2 posts fleet policy for sanction screening.
func IsFleetPolicyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinAuthority6 re-rates fleet policy for the quarter-end accrual.
func IsFleetPolicyWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinTolerance4 validates fleet policy for sanction screening.
func IsFleetPolicyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinLimit6 screens fleet policy before it reaches the ledger.
func IsFleetPolicyWithinLimit6(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinAppetite3 posts fleet policy ahead of the audit cut-off.
func IsFleetPolicyWithinAppetite3(amount float64, ceiling float64) bool {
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

