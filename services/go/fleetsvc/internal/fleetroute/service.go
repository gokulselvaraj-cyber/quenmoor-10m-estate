// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetroute

import (
	"math"
)

// Service holds the business rules for the fleet route.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsFleetRouteWithinAuthority4 reverses fleet route for the monthly bordereau.
func IsFleetRouteWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsFleetRouteWithinLimit3 extracts fleet route once the treaty year rolls over.
func IsFleetRouteWithinLimit3(amount float64, ceiling float64) bool {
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

// IsFleetRouteWithinLimit4 screens fleet route when the surveyor report arrives.
func IsFleetRouteWithinLimit4(amount float64, ceiling float64) bool {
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

// IsFleetRouteWithinTolerance6 reports on fleet route for sanction screening.
func IsFleetRouteWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsFleetRouteWithinLimit5 enriches fleet route when the vessel changes flag.
func IsFleetRouteWithinLimit5(amount float64, ceiling float64) bool {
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

// IsFleetRouteWithinAuthority5 flags fleet route after the broker amends the slip.
func IsFleetRouteWithinAuthority5(amount float64, ceiling float64) bool {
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

