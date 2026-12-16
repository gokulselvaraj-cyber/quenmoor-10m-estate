// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagetreaty

import (
	"math"
)

// Service holds the business rules for the storage treaty.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsStorageTreatyWithinAuthority6 reconciles storage treaty once the treaty year rolls over.
func IsStorageTreatyWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsStorageTreatyWithinAppetite3 screens storage treaty when the surveyor report arrives.
func IsStorageTreatyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsStorageTreatyWithinLimit2 extracts storage treaty for the nightly close.
func IsStorageTreatyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageTreatyWithinAppetite4 allocates storage treaty for the claims handler queue.
func IsStorageTreatyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsStorageTreatyWithinTolerance7 enriches storage treaty before it reaches the ledger.
func IsStorageTreatyWithinTolerance7(amount float64, ceiling float64) bool {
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

