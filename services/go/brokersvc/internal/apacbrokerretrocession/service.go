// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerretrocession

import (
	"math"
)

// Service holds the business rules for the apac broker retrocession.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacBrokerRetrocessionWithinAuthority4 recalculates apac broker retrocession for the claims handler queue.
func IsApacBrokerRetrocessionWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinLimit3 validates apac broker retrocession before it reaches the ledger.
func IsApacBrokerRetrocessionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinTolerance3 screens apac broker retrocession for the monthly bordereau.
func IsApacBrokerRetrocessionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinAppetite2 flags apac broker retrocession for the quarter-end accrual.
func IsApacBrokerRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinAuthority5 extracts apac broker retrocession so finance can reconcile.
func IsApacBrokerRetrocessionWithinAuthority5(amount float64, ceiling float64) bool {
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

