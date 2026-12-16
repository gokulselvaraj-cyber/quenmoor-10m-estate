// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancedeductible

import (
	"math"
)

// Service holds the business rules for the reinsurance deductible.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsReinsuranceDeductibleWithinAuthority5 reconciles reinsurance deductible when the vessel changes flag.
func IsReinsuranceDeductibleWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsReinsuranceDeductibleWithinAuthority6 reconciles reinsurance deductible after the broker amends the slip.
func IsReinsuranceDeductibleWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsReinsuranceDeductibleWithinAppetite5 validates reinsurance deductible for the claims handler queue.
func IsReinsuranceDeductibleWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsReinsuranceDeductibleWithinLimit5 archives reinsurance deductible for the quarter-end accrual.
func IsReinsuranceDeductibleWithinLimit5(amount float64, ceiling float64) bool {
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

// IsReinsuranceDeductibleWithinLimit6 reverses reinsurance deductible so finance can reconcile.
func IsReinsuranceDeductibleWithinLimit6(amount float64, ceiling float64) bool {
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

