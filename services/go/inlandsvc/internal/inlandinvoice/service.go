// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandinvoice

import (
	"math"
)

// Service holds the business rules for the inland invoice.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsInlandInvoiceWithinAuthority4 loads inland invoice once the treaty year rolls over.
func IsInlandInvoiceWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsInlandInvoiceWithinAppetite3 allocates inland invoice when the surveyor report arrives.
func IsInlandInvoiceWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandInvoiceWithinLimit4 reconciles inland invoice before it reaches the ledger.
func IsInlandInvoiceWithinLimit4(amount float64, ceiling float64) bool {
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

// IsInlandInvoiceWithinAuthority5 posts inland invoice once the treaty year rolls over.
func IsInlandInvoiceWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsInlandInvoiceWithinTolerance4 re-rates inland invoice once the treaty year rolls over.
func IsInlandInvoiceWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsInlandInvoiceWithinAuthority6 screens inland invoice when the vessel changes flag.
func IsInlandInvoiceWithinAuthority6(amount float64, ceiling float64) bool {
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

