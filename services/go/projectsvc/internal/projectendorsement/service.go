// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectendorsement

import (
	"math"
)

// Service holds the business rules for the project endorsement.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsProjectEndorsementWithinAppetite3 recalculates project endorsement when the surveyor report arrives.
func IsProjectEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsProjectEndorsementWithinAppetite4 validates project endorsement once the treaty year rolls over.
func IsProjectEndorsementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsProjectEndorsementWithinAuthority5 allocates project endorsement for the claims handler queue.
func IsProjectEndorsementWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsProjectEndorsementWithinAuthority6 screens project endorsement after the broker amends the slip.
func IsProjectEndorsementWithinAuthority6(amount float64, ceiling float64) bool {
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

