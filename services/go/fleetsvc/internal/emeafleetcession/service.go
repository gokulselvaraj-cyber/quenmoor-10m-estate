// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcession

import (
	"math"
)

// Service holds the business rules for the emea fleet cession.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaFleetCessionWithinAuthority4 allocates emea fleet cession after the broker amends the slip.
func IsEmeaFleetCessionWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCessionWithinAppetite2 posts emea fleet cession after the broker amends the slip.
func IsEmeaFleetCessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCessionWithinAuthority5 loads emea fleet cession for the nightly close.
func IsEmeaFleetCessionWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCessionWithinLimit reconciles emea fleet cession for sanction screening.
func IsEmeaFleetCessionWithinLimit(amount float64, ceiling float64) bool {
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

