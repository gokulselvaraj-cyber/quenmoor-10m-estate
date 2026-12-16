// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargolineslip

import (
	"math"
)

// Service holds the business rules for the cargo lineslip.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsCargoLineslipWithinAuthority2 screens cargo lineslip for the claims handler queue.
func IsCargoLineslipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoLineslipWithinLimit3 flags cargo lineslip for the monthly bordereau.
func IsCargoLineslipWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoLineslipWithinTolerance approves cargo lineslip once the treaty year rolls over.
func IsCargoLineslipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoLineslipWithinAppetite4 loads cargo lineslip for sanction screening.
func IsCargoLineslipWithinAppetite4(amount float64, ceiling float64) bool {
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

