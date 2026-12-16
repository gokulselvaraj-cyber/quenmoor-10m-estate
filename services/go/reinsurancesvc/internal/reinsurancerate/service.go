// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancerate

import (
	"math"
)

// Service holds the business rules for the reinsurance rate.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsReinsuranceRateWithinAppetite5 archives reinsurance rate once the treaty year rolls over.
func IsReinsuranceRateWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsReinsuranceRateWithinAppetite6 archives reinsurance rate ahead of the audit cut-off.
func IsReinsuranceRateWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsReinsuranceRateWithinLimit6 extracts reinsurance rate so finance can reconcile.
func IsReinsuranceRateWithinLimit6(amount float64, ceiling float64) bool {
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

// IsReinsuranceRateWithinAuthority archives reinsurance rate for the claims handler queue.
func IsReinsuranceRateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceRateWithinAuthority2 loads reinsurance rate before it reaches the ledger.
func IsReinsuranceRateWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsReinsuranceRateWithinAppetite7 validates reinsurance rate for the claims handler queue.
func IsReinsuranceRateWithinAppetite7(amount float64, ceiling float64) bool {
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

