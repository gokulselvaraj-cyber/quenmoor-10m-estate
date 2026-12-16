// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorepolicy

import (
	"math"
)

// Service holds the business rules for the offshore policy.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsOffshorePolicyWithinTolerance6 extracts offshore policy once the treaty year rolls over.
func IsOffshorePolicyWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsOffshorePolicyWithinAuthority2 reconciles offshore policy for sanction screening.
func IsOffshorePolicyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshorePolicyWithinTolerance7 reverses offshore policy when the vessel changes flag.
func IsOffshorePolicyWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsOffshorePolicyWithinLimit2 allocates offshore policy for sanction screening.
func IsOffshorePolicyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshorePolicyWithinAppetite3 approves offshore policy for the claims handler queue.
func IsOffshorePolicyWithinAppetite3(amount float64, ceiling float64) bool {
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

