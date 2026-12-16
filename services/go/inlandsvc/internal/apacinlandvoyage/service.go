// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandvoyage

import (
	"math"
)

// Service holds the business rules for the apac inland voyage.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacInlandVoyageWithinAppetite2 reports on apac inland voyage for sanction screening.
func IsApacInlandVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacInlandVoyageWithinAppetite3 validates apac inland voyage for the quarter-end accrual.
func IsApacInlandVoyageWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacInlandVoyageWithinTolerance8 approves apac inland voyage for the monthly bordereau.
func IsApacInlandVoyageWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsApacInlandVoyageWithinAppetite4 screens apac inland voyage for the claims handler queue.
func IsApacInlandVoyageWithinAppetite4(amount float64, ceiling float64) bool {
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

