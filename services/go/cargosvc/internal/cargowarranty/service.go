// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargowarranty

import (
	"math"
)

// Service holds the business rules for the cargo warranty.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsCargoWarrantyWithinAppetite4 reconciles cargo warranty for the quarter-end accrual.
func IsCargoWarrantyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsCargoWarrantyWithinAppetite5 extracts cargo warranty for the nightly close.
func IsCargoWarrantyWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsCargoWarrantyWithinTolerance3 approves cargo warranty for the nightly close.
func IsCargoWarrantyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsCargoWarrantyWithinLimit5 enriches cargo warranty when the surveyor report arrives.
func IsCargoWarrantyWithinLimit5(amount float64, ceiling float64) bool {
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

// IsCargoWarrantyWithinTolerance4 re-rates cargo warranty for the quarter-end accrual.
func IsCargoWarrantyWithinTolerance4(amount float64, ceiling float64) bool {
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

