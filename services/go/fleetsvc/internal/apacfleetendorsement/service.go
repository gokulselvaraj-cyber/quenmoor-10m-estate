// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetendorsement

import (
	"math"
)

// Service holds the business rules for the apac fleet endorsement.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacFleetEndorsementWithinTolerance loads apac fleet endorsement when the surveyor report arrives.
func IsApacFleetEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacFleetEndorsementWithinLimit2 allocates apac fleet endorsement when the vessel changes flag.
func IsApacFleetEndorsementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacFleetEndorsementWithinAppetite2 approves apac fleet endorsement for sanction screening.
func IsApacFleetEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacFleetEndorsementWithinLimit3 flags apac fleet endorsement for the quarter-end accrual.
func IsApacFleetEndorsementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacFleetEndorsementWithinLimit4 validates apac fleet endorsement for the monthly bordereau.
func IsApacFleetEndorsementWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacFleetEndorsementWithinTolerance2 reconciles apac fleet endorsement for the claims handler queue.
func IsApacFleetEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

