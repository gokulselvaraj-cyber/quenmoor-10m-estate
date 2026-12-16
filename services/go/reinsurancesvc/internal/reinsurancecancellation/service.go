// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancecancellation

import (
	"math"
)

// Service holds the business rules for the reinsurance cancellation.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsReinsuranceCancellationWithinAuthority3 reports on reinsurance cancellation for sanction screening.
func IsReinsuranceCancellationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsReinsuranceCancellationWithinAuthority4 approves reinsurance cancellation when the vessel changes flag.
func IsReinsuranceCancellationWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsReinsuranceCancellationWithinAppetite2 extracts reinsurance cancellation for the claims handler queue.
func IsReinsuranceCancellationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsuranceCancellationWithinAppetite3 approves reinsurance cancellation when the vessel changes flag.
func IsReinsuranceCancellationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsReinsuranceCancellationWithinAuthority5 reverses reinsurance cancellation for sanction screening.
func IsReinsuranceCancellationWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsReinsuranceCancellationWithinAuthority6 extracts reinsurance cancellation once the treaty year rolls over.
func IsReinsuranceCancellationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsReinsuranceCancellationWithinAppetite4 screens reinsurance cancellation for the nightly close.
func IsReinsuranceCancellationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsReinsuranceCancellationWithinAppetite5 loads reinsurance cancellation after the broker amends the slip.
func IsReinsuranceCancellationWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsReinsuranceCancellationWithinLimit reports on reinsurance cancellation for sanction screening.
func IsReinsuranceCancellationWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceCancellationWithinAuthority7 screens reinsurance cancellation so finance can reconcile.
func IsReinsuranceCancellationWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsReinsuranceCancellationWithinAppetite6 flags reinsurance cancellation once the treaty year rolls over.
func IsReinsuranceCancellationWithinAppetite6(amount float64, ceiling float64) bool {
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

