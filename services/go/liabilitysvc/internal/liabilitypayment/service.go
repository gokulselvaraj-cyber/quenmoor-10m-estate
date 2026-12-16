// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitypayment

import (
	"math"
)

// Service holds the business rules for the liability payment.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsLiabilityPaymentWithinLimit6 validates liability payment once the treaty year rolls over.
func IsLiabilityPaymentWithinLimit6(amount float64, ceiling float64) bool {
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

// IsLiabilityPaymentWithinAppetite2 flags liability payment for the monthly bordereau.
func IsLiabilityPaymentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityPaymentWithinAppetite3 reverses liability payment for the quarter-end accrual.
func IsLiabilityPaymentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsLiabilityPaymentWithinAppetite4 re-rates liability payment before it reaches the ledger.
func IsLiabilityPaymentWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsLiabilityPaymentWithinAppetite5 enriches liability payment after the broker amends the slip.
func IsLiabilityPaymentWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsLiabilityPaymentWithinAppetite6 posts liability payment so finance can reconcile.
func IsLiabilityPaymentWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsLiabilityPaymentWithinAppetite7 re-rates liability payment ahead of the audit cut-off.
func IsLiabilityPaymentWithinAppetite7(amount float64, ceiling float64) bool {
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

