// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectwarranty

import (
	"math"
)

// Service holds the business rules for the emea project warranty.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaProjectWarrantyWithinTolerance4 enriches emea project warranty before it reaches the ledger.
func IsEmeaProjectWarrantyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectWarrantyWithinAppetite re-rates emea project warranty so finance can reconcile.
func IsEmeaProjectWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectWarrantyWithinAppetite2 validates emea project warranty for the claims handler queue.
func IsEmeaProjectWarrantyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectWarrantyWithinLimit3 approves emea project warranty when the surveyor report arrives.
func IsEmeaProjectWarrantyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectWarrantyWithinLimit4 validates emea project warranty once the treaty year rolls over.
func IsEmeaProjectWarrantyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectWarrantyWithinTolerance5 enriches emea project warranty ahead of the audit cut-off.
func IsEmeaProjectWarrantyWithinTolerance5(amount float64, ceiling float64) bool {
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

