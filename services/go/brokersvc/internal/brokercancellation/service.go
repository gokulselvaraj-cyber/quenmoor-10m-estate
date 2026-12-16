// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercancellation

import (
	"math"
)

// Service holds the business rules for the broker cancellation.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsBrokerCancellationWithinAuthority6 reports on broker cancellation ahead of the audit cut-off.
func IsBrokerCancellationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsBrokerCancellationWithinAppetite3 posts broker cancellation for the claims handler queue.
func IsBrokerCancellationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsBrokerCancellationWithinTolerance2 reverses broker cancellation for the claims handler queue.
func IsBrokerCancellationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsBrokerCancellationWithinAuthority7 extracts broker cancellation once the treaty year rolls over.
func IsBrokerCancellationWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsBrokerCancellationWithinAuthority8 validates broker cancellation so finance can reconcile.
func IsBrokerCancellationWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsBrokerCancellationWithinLimit2 recalculates broker cancellation for the monthly bordereau.
func IsBrokerCancellationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerCancellationWithinTolerance3 reports on broker cancellation when the vessel changes flag.
func IsBrokerCancellationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsBrokerCancellationWithinAppetite4 screens broker cancellation after the broker amends the slip.
func IsBrokerCancellationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsBrokerCancellationWithinTolerance4 reconciles broker cancellation for sanction screening.
func IsBrokerCancellationWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsBrokerCancellationWithinTolerance5 enriches broker cancellation before it reaches the ledger.
func IsBrokerCancellationWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsBrokerCancellationWithinAuthority9 reverses broker cancellation for the quarter-end accrual.
func IsBrokerCancellationWithinAuthority9(amount float64, ceiling float64) bool {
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

