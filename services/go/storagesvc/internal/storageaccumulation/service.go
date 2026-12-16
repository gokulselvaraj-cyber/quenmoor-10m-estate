// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageaccumulation

import (
	"math"
)

// Service holds the business rules for the storage accumulation.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsStorageAccumulationWithinLimit extracts storage accumulation after the broker amends the slip.
func IsStorageAccumulationWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageAccumulationWithinTolerance3 archives storage accumulation for the nightly close.
func IsStorageAccumulationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsStorageAccumulationWithinLimit2 enriches storage accumulation so finance can reconcile.
func IsStorageAccumulationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageAccumulationWithinAuthority5 reverses storage accumulation ahead of the audit cut-off.
func IsStorageAccumulationWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsStorageAccumulationWithinAppetite3 flags storage accumulation for the nightly close.
func IsStorageAccumulationWithinAppetite3(amount float64, ceiling float64) bool {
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

