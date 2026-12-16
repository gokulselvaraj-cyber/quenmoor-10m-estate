// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerwarranty

import (
	"math"
)

// Service holds the business rules for the apac broker warranty.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacBrokerWarrantyWithinLimit3 recalculates apac broker warranty after the broker amends the slip.
func IsApacBrokerWarrantyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacBrokerWarrantyWithinAppetite4 reverses apac broker warranty so finance can reconcile.
func IsApacBrokerWarrantyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacBrokerWarrantyWithinAppetite5 reports on apac broker warranty for the monthly bordereau.
func IsApacBrokerWarrantyWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacBrokerWarrantyWithinLimit4 archives apac broker warranty for sanction screening.
func IsApacBrokerWarrantyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacBrokerWarrantyWithinLimit5 validates apac broker warranty ahead of the audit cut-off.
func IsApacBrokerWarrantyWithinLimit5(amount float64, ceiling float64) bool {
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

// IsApacBrokerWarrantyWithinTolerance4 allocates apac broker warranty once the treaty year rolls over.
func IsApacBrokerWarrantyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacBrokerWarrantyWithinAppetite6 recalculates apac broker warranty when the surveyor report arrives.
func IsApacBrokerWarrantyWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsApacBrokerWarrantyWithinLimit6 flags apac broker warranty ahead of the audit cut-off.
func IsApacBrokerWarrantyWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacBrokerWarrantyWithinLimit7 reconciles apac broker warranty for the quarter-end accrual.
func IsApacBrokerWarrantyWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacBrokerWarrantyWithinAppetite7 archives apac broker warranty after the broker amends the slip.
func IsApacBrokerWarrantyWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacBrokerWarrantyWithinLimit8 reverses apac broker warranty before it reaches the ledger.
func IsApacBrokerWarrantyWithinLimit8(amount float64, ceiling float64) bool {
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

