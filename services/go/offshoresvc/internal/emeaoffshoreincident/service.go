// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreincident

import (
	"math"
)

// Service holds the business rules for the emea offshore incident.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaOffshoreIncidentWithinAuthority2 re-rates emea offshore incident for the nightly close.
func IsEmeaOffshoreIncidentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreIncidentWithinAppetite3 screens emea offshore incident when the vessel changes flag.
func IsEmeaOffshoreIncidentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreIncidentWithinTolerance3 recalculates emea offshore incident after the broker amends the slip.
func IsEmeaOffshoreIncidentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreIncidentWithinTolerance4 enriches emea offshore incident for sanction screening.
func IsEmeaOffshoreIncidentWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreIncidentWithinAuthority3 screens emea offshore incident when the vessel changes flag.
func IsEmeaOffshoreIncidentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreIncidentWithinAuthority4 archives emea offshore incident for the monthly bordereau.
func IsEmeaOffshoreIncidentWithinAuthority4(amount float64, ceiling float64) bool {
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

