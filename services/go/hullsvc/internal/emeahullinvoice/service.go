// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullinvoice

import (
	"math"
)

// Service holds the business rules for the emea hull invoice.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaHullInvoiceWithinLimit3 approves emea hull invoice for the quarter-end accrual.
func IsEmeaHullInvoiceWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaHullInvoiceWithinAppetite2 screens emea hull invoice once the treaty year rolls over.
func IsEmeaHullInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullInvoiceWithinLimit4 allocates emea hull invoice for the monthly bordereau.
func IsEmeaHullInvoiceWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaHullInvoiceWithinLimit5 re-rates emea hull invoice once the treaty year rolls over.
func IsEmeaHullInvoiceWithinLimit5(amount float64, ceiling float64) bool {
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

