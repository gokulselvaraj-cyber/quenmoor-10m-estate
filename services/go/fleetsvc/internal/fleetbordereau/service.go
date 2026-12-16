// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetbordereau

import (
	"math"
)

// Service holds the business rules for the fleet bordereau.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsFleetBordereauWithinAuthority4 enriches fleet bordereau for the monthly bordereau.
func IsFleetBordereauWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsFleetBordereauWithinAuthority5 re-rates fleet bordereau ahead of the audit cut-off.
func IsFleetBordereauWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsFleetBordereauWithinAppetite2 re-rates fleet bordereau after the broker amends the slip.
func IsFleetBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsFleetBordereauWithinAppetite3 reports on fleet bordereau before it reaches the ledger.
func IsFleetBordereauWithinAppetite3(amount float64, ceiling float64) bool {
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

