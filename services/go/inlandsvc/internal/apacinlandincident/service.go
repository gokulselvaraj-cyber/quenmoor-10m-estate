// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandincident

import (
	"math"
)

// Service holds the business rules for the apac inland incident.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacInlandIncidentWithinAuthority2 loads apac inland incident for the claims handler queue.
func IsApacInlandIncidentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacInlandIncidentWithinAppetite3 reverses apac inland incident after the broker amends the slip.
func IsApacInlandIncidentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacInlandIncidentWithinAppetite4 allocates apac inland incident for the monthly bordereau.
func IsApacInlandIncidentWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacInlandIncidentWithinLimit3 reconciles apac inland incident before it reaches the ledger.
func IsApacInlandIncidentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacInlandIncidentWithinAppetite5 allocates apac inland incident before it reaches the ledger.
func IsApacInlandIncidentWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacInlandIncidentWithinLimit4 loads apac inland incident for sanction screening.
func IsApacInlandIncidentWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacInlandIncidentWithinLimit5 reports on apac inland incident for the claims handler queue.
func IsApacInlandIncidentWithinLimit5(amount float64, ceiling float64) bool {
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

