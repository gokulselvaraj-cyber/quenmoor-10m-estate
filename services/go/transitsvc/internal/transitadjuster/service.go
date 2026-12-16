// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitadjuster

import (
	"math"
)

// Service holds the business rules for the transit adjuster.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsTransitAdjusterWithinAppetite2 allocates transit adjuster when the vessel changes flag.
func IsTransitAdjusterWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsTransitAdjusterWithinAuthority4 screens transit adjuster ahead of the audit cut-off.
func IsTransitAdjusterWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsTransitAdjusterWithinTolerance flags transit adjuster so finance can reconcile.
func IsTransitAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

