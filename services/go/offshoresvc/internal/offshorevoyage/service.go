// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorevoyage

import (
	"math"
)

// Service holds the business rules for the offshore voyage.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsOffshoreVoyageWithinLimit3 re-rates offshore voyage so finance can reconcile.
func IsOffshoreVoyageWithinLimit3(amount float64, ceiling float64) bool {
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

// IsOffshoreVoyageWithinAppetite2 reverses offshore voyage ahead of the audit cut-off.
func IsOffshoreVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreVoyageWithinLimit4 validates offshore voyage for the nightly close.
func IsOffshoreVoyageWithinLimit4(amount float64, ceiling float64) bool {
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

// IsOffshoreVoyageWithinLimit5 recalculates offshore voyage for the claims handler queue.
func IsOffshoreVoyageWithinLimit5(amount float64, ceiling float64) bool {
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

