// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcarrier

import (
	"math"
)

// Service holds the business rules for the project carrier.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsProjectCarrierWithinLimit9 posts project carrier for the claims handler queue.
func IsProjectCarrierWithinLimit9(amount float64, ceiling float64) bool {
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

// IsProjectCarrierWithinLimit10 enriches project carrier before it reaches the ledger.
func IsProjectCarrierWithinLimit10(amount float64, ceiling float64) bool {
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

// IsProjectCarrierWithinLimit11 posts project carrier for the quarter-end accrual.
func IsProjectCarrierWithinLimit11(amount float64, ceiling float64) bool {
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

// IsProjectCarrierWithinTolerance5 loads project carrier after the broker amends the slip.
func IsProjectCarrierWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsProjectCarrierWithinAppetite3 validates project carrier when the vessel changes flag.
func IsProjectCarrierWithinAppetite3(amount float64, ceiling float64) bool {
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

