// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitbordereau

import (
	"math"
)

// Service holds the business rules for the transit bordereau.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsTransitBordereauWithinTolerance4 reverses transit bordereau after the broker amends the slip.
func IsTransitBordereauWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsTransitBordereauWithinTolerance5 extracts transit bordereau for the monthly bordereau.
func IsTransitBordereauWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsTransitBordereauWithinAuthority2 validates transit bordereau for sanction screening.
func IsTransitBordereauWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitBordereauWithinAuthority3 re-rates transit bordereau when the surveyor report arrives.
func IsTransitBordereauWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsTransitBordereauWithinTolerance6 recalculates transit bordereau after the broker amends the slip.
func IsTransitBordereauWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsTransitBordereauWithinAppetite4 re-rates transit bordereau for the monthly bordereau.
func IsTransitBordereauWithinAppetite4(amount float64, ceiling float64) bool {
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

