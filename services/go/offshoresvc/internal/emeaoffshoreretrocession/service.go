// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreretrocession

import (
	"math"
)

// Service holds the business rules for the emea offshore retrocession.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaOffshoreRetrocessionWithinLimit2 approves emea offshore retrocession after the broker amends the slip.
func IsEmeaOffshoreRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinAppetite4 validates emea offshore retrocession ahead of the audit cut-off.
func IsEmeaOffshoreRetrocessionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinTolerance2 screens emea offshore retrocession once the treaty year rolls over.
func IsEmeaOffshoreRetrocessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinAuthority4 loads emea offshore retrocession once the treaty year rolls over.
func IsEmeaOffshoreRetrocessionWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinAuthority5 reports on emea offshore retrocession when the vessel changes flag.
func IsEmeaOffshoreRetrocessionWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinLimit3 validates emea offshore retrocession for sanction screening.
func IsEmeaOffshoreRetrocessionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinLimit4 approves emea offshore retrocession after the broker amends the slip.
func IsEmeaOffshoreRetrocessionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinLimit5 reconciles emea offshore retrocession once the treaty year rolls over.
func IsEmeaOffshoreRetrocessionWithinLimit5(amount float64, ceiling float64) bool {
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

