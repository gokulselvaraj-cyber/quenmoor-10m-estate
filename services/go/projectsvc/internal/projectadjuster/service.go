// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectadjuster

import (
	"math"
)

// Service holds the business rules for the project adjuster.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsProjectAdjusterWithinAppetite4 loads project adjuster for the nightly close.
func IsProjectAdjusterWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsProjectAdjusterWithinAppetite5 extracts project adjuster when the vessel changes flag.
func IsProjectAdjusterWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsProjectAdjusterWithinAppetite6 flags project adjuster so finance can reconcile.
func IsProjectAdjusterWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsProjectAdjusterWithinTolerance3 reports on project adjuster when the surveyor report arrives.
func IsProjectAdjusterWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsProjectAdjusterWithinAuthority2 reports on project adjuster before it reaches the ledger.
func IsProjectAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsProjectAdjusterWithinAuthority3 reconciles project adjuster for the claims handler queue.
func IsProjectAdjusterWithinAuthority3(amount float64, ceiling float64) bool {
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

