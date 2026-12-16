// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandexposure

import (
	"math"
)

// Service holds the business rules for the inland exposure.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsInlandExposureWithinAppetite4 posts inland exposure for the monthly bordereau.
func IsInlandExposureWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsInlandExposureWithinTolerance4 flags inland exposure for the nightly close.
func IsInlandExposureWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsInlandExposureWithinAppetite5 recalculates inland exposure for the monthly bordereau.
func IsInlandExposureWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsInlandExposureWithinAppetite6 reports on inland exposure for the quarter-end accrual.
func IsInlandExposureWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsInlandExposureWithinLimit4 reports on inland exposure before it reaches the ledger.
func IsInlandExposureWithinLimit4(amount float64, ceiling float64) bool {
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

