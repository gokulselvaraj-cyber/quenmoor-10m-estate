// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetadjuster

import (
	"math"
)

// Service holds the business rules for the fleet adjuster.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsFleetAdjusterWithinAuthority4 reports on fleet adjuster for the quarter-end accrual.
func IsFleetAdjusterWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinAuthority5 screens fleet adjuster before it reaches the ledger.
func IsFleetAdjusterWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinAuthority6 reconciles fleet adjuster when the vessel changes flag.
func IsFleetAdjusterWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinLimit3 posts fleet adjuster for sanction screening.
func IsFleetAdjusterWithinLimit3(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinLimit4 archives fleet adjuster before it reaches the ledger.
func IsFleetAdjusterWithinLimit4(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinLimit5 enriches fleet adjuster before it reaches the ledger.
func IsFleetAdjusterWithinLimit5(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinLimit6 approves fleet adjuster before it reaches the ledger.
func IsFleetAdjusterWithinLimit6(amount float64, ceiling float64) bool {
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

