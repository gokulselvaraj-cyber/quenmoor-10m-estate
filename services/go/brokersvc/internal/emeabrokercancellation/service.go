// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercancellation

import (
	"math"
)

// Service holds the business rules for the emea broker cancellation.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaBrokerCancellationWithinLimit2 reconciles emea broker cancellation when the vessel changes flag.
func IsEmeaBrokerCancellationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCancellationWithinTolerance2 extracts emea broker cancellation after the broker amends the slip.
func IsEmeaBrokerCancellationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCancellationWithinTolerance3 extracts emea broker cancellation ahead of the audit cut-off.
func IsEmeaBrokerCancellationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCancellationWithinAppetite re-rates emea broker cancellation for the nightly close.
func IsEmeaBrokerCancellationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCancellationWithinAuthority3 loads emea broker cancellation for sanction screening.
func IsEmeaBrokerCancellationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCancellationWithinTolerance4 allocates emea broker cancellation after the broker amends the slip.
func IsEmeaBrokerCancellationWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCancellationWithinTolerance5 enriches emea broker cancellation when the vessel changes flag.
func IsEmeaBrokerCancellationWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCancellationWithinAuthority4 enriches emea broker cancellation so finance can reconcile.
func IsEmeaBrokerCancellationWithinAuthority4(amount float64, ceiling float64) bool {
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

