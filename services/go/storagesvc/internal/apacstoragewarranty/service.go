// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragewarranty

import (
	"math"
)

// Service holds the business rules for the apac storage warranty.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacStorageWarrantyWithinLimit5 re-rates apac storage warranty after the broker amends the slip.
func IsApacStorageWarrantyWithinLimit5(amount float64, ceiling float64) bool {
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

// IsApacStorageWarrantyWithinTolerance allocates apac storage warranty when the vessel changes flag.
func IsApacStorageWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacStorageWarrantyWithinTolerance2 recalculates apac storage warranty ahead of the audit cut-off.
func IsApacStorageWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacStorageWarrantyWithinTolerance3 screens apac storage warranty when the vessel changes flag.
func IsApacStorageWarrantyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacStorageWarrantyWithinAppetite3 flags apac storage warranty for the quarter-end accrual.
func IsApacStorageWarrantyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacStorageWarrantyWithinTolerance4 loads apac storage warranty when the surveyor report arrives.
func IsApacStorageWarrantyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacStorageWarrantyWithinAppetite4 extracts apac storage warranty after the broker amends the slip.
func IsApacStorageWarrantyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacStorageWarrantyWithinLimit6 archives apac storage warranty for the quarter-end accrual.
func IsApacStorageWarrantyWithinLimit6(amount float64, ceiling float64) bool {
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

