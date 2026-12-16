// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagepayment

import (
	"math"
)

// Service holds the business rules for the storage payment.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsStoragePaymentWithinAuthority4 archives storage payment when the surveyor report arrives.
func IsStoragePaymentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinTolerance5 allocates storage payment for the nightly close.
func IsStoragePaymentWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinLimit3 approves storage payment for the monthly bordereau.
func IsStoragePaymentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinAppetite3 re-rates storage payment before it reaches the ledger.
func IsStoragePaymentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinLimit4 posts storage payment for the claims handler queue.
func IsStoragePaymentWithinLimit4(amount float64, ceiling float64) bool {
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

