// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcurrency

import (
	"math"
)

// Service holds the business rules for the transit currency.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsTransitCurrencyWithinLimit4 reconciles transit currency for the monthly bordereau.
func IsTransitCurrencyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsTransitCurrencyWithinLimit5 recalculates transit currency for the quarter-end accrual.
func IsTransitCurrencyWithinLimit5(amount float64, ceiling float64) bool {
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

// IsTransitCurrencyWithinTolerance5 approves transit currency for the nightly close.
func IsTransitCurrencyWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsTransitCurrencyWithinAppetite reports on transit currency once the treaty year rolls over.
func IsTransitCurrencyWithinAppetite(amount float64, ceiling float64) bool {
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

