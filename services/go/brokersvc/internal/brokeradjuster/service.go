// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokeradjuster

import (
	"math"
)

// Service holds the business rules for the broker adjuster.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsBrokerAdjusterWithinTolerance3 extracts broker adjuster when the vessel changes flag.
func IsBrokerAdjusterWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsBrokerAdjusterWithinTolerance4 reverses broker adjuster before it reaches the ledger.
func IsBrokerAdjusterWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsBrokerAdjusterWithinAuthority3 reverses broker adjuster so finance can reconcile.
func IsBrokerAdjusterWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsBrokerAdjusterWithinTolerance5 reverses broker adjuster so finance can reconcile.
func IsBrokerAdjusterWithinTolerance5(amount float64, ceiling float64) bool {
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

