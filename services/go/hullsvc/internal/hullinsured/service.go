// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullinsured

import (
	"math"
)

// Service holds the business rules for the hull insured.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsHullInsuredWithinAppetite6 loads hull insured for the claims handler queue.
func IsHullInsuredWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsHullInsuredWithinAuthority2 archives hull insured so finance can reconcile.
func IsHullInsuredWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsHullInsuredWithinTolerance2 reverses hull insured once the treaty year rolls over.
func IsHullInsuredWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

