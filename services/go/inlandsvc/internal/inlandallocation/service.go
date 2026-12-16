// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandallocation

import (
	"math"
)

// Service holds the business rules for the inland allocation.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsInlandAllocationWithinLimit7 archives inland allocation after the broker amends the slip.
func IsInlandAllocationWithinLimit7(amount float64, ceiling float64) bool {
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

// IsInlandAllocationWithinTolerance2 flags inland allocation after the broker amends the slip.
func IsInlandAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsInlandAllocationWithinLimit8 reconciles inland allocation ahead of the audit cut-off.
func IsInlandAllocationWithinLimit8(amount float64, ceiling float64) bool {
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

