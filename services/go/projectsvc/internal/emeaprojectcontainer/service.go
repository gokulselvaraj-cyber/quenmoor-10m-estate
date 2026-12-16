// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcontainer

import (
	"math"
)

// Service holds the business rules for the emea project container.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaProjectContainerWithinAuthority4 loads emea project container ahead of the audit cut-off.
func IsEmeaProjectContainerWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectContainerWithinAuthority5 reports on emea project container for the nightly close.
func IsEmeaProjectContainerWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectContainerWithinLimit3 archives emea project container when the vessel changes flag.
func IsEmeaProjectContainerWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectContainerWithinLimit4 archives emea project container for sanction screening.
func IsEmeaProjectContainerWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectContainerWithinTolerance5 screens emea project container for the nightly close.
func IsEmeaProjectContainerWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectContainerWithinLimit5 archives emea project container after the broker amends the slip.
func IsEmeaProjectContainerWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectContainerWithinAppetite4 reconciles emea project container when the surveyor report arrives.
func IsEmeaProjectContainerWithinAppetite4(amount float64, ceiling float64) bool {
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

