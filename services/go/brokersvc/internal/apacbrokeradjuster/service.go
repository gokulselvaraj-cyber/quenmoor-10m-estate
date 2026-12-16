// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokeradjuster

import (
	"math"
)

// Service holds the business rules for the apac broker adjuster.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacBrokerAdjusterWithinTolerance7 screens apac broker adjuster for the quarter-end accrual.
func IsApacBrokerAdjusterWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsApacBrokerAdjusterWithinTolerance8 recalculates apac broker adjuster for the nightly close.
func IsApacBrokerAdjusterWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsApacBrokerAdjusterWithinLimit3 allocates apac broker adjuster for the quarter-end accrual.
func IsApacBrokerAdjusterWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacBrokerAdjusterWithinAuthority5 loads apac broker adjuster after the broker amends the slip.
func IsApacBrokerAdjusterWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsApacBrokerAdjusterWithinLimit4 flags apac broker adjuster when the surveyor report arrives.
func IsApacBrokerAdjusterWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacBrokerAdjusterWithinTolerance9 extracts apac broker adjuster for the quarter-end accrual.
func IsApacBrokerAdjusterWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsApacBrokerAdjusterWithinAppetite5 loads apac broker adjuster when the surveyor report arrives.
func IsApacBrokerAdjusterWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacBrokerAdjusterWithinAppetite6 extracts apac broker adjuster when the surveyor report arrives.
func IsApacBrokerAdjusterWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsApacBrokerAdjusterWithinLimit5 validates apac broker adjuster ahead of the audit cut-off.
func IsApacBrokerAdjusterWithinLimit5(amount float64, ceiling float64) bool {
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

