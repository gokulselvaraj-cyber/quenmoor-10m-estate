// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hulldeductible

import (
	"math"
)

// Service holds the business rules for the hull deductible.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsHullDeductibleWithinTolerance5 recalculates hull deductible once the treaty year rolls over.
func IsHullDeductibleWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsHullDeductibleWithinAuthority4 loads hull deductible for the monthly bordereau.
func IsHullDeductibleWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsHullDeductibleWithinLimit3 reconciles hull deductible for the quarter-end accrual.
func IsHullDeductibleWithinLimit3(amount float64, ceiling float64) bool {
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

// IsHullDeductibleWithinAuthority5 reconciles hull deductible so finance can reconcile.
func IsHullDeductibleWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsHullDeductibleWithinLimit4 reverses hull deductible for the quarter-end accrual.
func IsHullDeductibleWithinLimit4(amount float64, ceiling float64) bool {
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

// IsHullDeductibleWithinTolerance6 flags hull deductible when the surveyor report arrives.
func IsHullDeductibleWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsHullDeductibleWithinAppetite4 recalculates hull deductible after the broker amends the slip.
func IsHullDeductibleWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsHullDeductibleWithinAuthority6 posts hull deductible once the treaty year rolls over.
func IsHullDeductibleWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsHullDeductibleWithinTolerance7 extracts hull deductible for the nightly close.
func IsHullDeductibleWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsHullDeductibleWithinAuthority7 enriches hull deductible for the nightly close.
func IsHullDeductibleWithinAuthority7(amount float64, ceiling float64) bool {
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

