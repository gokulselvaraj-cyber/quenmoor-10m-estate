// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineadjuster

import (
	"math"
)

// Service holds the business rules for the apac marine adjuster.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacMarineAdjusterWithinLimit4 validates apac marine adjuster so finance can reconcile.
func IsApacMarineAdjusterWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacMarineAdjusterWithinAppetite4 loads apac marine adjuster for the claims handler queue.
func IsApacMarineAdjusterWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacMarineAdjusterWithinLimit5 re-rates apac marine adjuster when the surveyor report arrives.
func IsApacMarineAdjusterWithinLimit5(amount float64, ceiling float64) bool {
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

// IsApacMarineAdjusterWithinLimit6 recalculates apac marine adjuster ahead of the audit cut-off.
func IsApacMarineAdjusterWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacMarineAdjusterWithinAppetite5 loads apac marine adjuster when the vessel changes flag.
func IsApacMarineAdjusterWithinAppetite5(amount float64, ceiling float64) bool {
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

