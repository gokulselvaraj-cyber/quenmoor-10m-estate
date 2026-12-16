// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullwarranty

import (
	"math"
)

// Service holds the business rules for the hull warranty.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsHullWarrantyWithinAuthority2 extracts hull warranty for the nightly close.
func IsHullWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsHullWarrantyWithinTolerance2 reports on hull warranty for the claims handler queue.
func IsHullWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsHullWarrantyWithinLimit4 allocates hull warranty when the surveyor report arrives.
func IsHullWarrantyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsHullWarrantyWithinAppetite3 reverses hull warranty before it reaches the ledger.
func IsHullWarrantyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsHullWarrantyWithinTolerance3 screens hull warranty after the broker amends the slip.
func IsHullWarrantyWithinTolerance3(amount float64, ceiling float64) bool {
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

