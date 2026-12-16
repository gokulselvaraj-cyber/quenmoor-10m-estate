// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojecttariff

import (
	"math"
)

// Service holds the business rules for the emea project tariff.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaProjectTariffWithinAuthority4 validates emea project tariff for the nightly close.
func IsEmeaProjectTariffWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTariffWithinLimit5 flags emea project tariff for the claims handler queue.
func IsEmeaProjectTariffWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTariffWithinLimit6 reverses emea project tariff for the quarter-end accrual.
func IsEmeaProjectTariffWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTariffWithinTolerance3 validates emea project tariff for the quarter-end accrual.
func IsEmeaProjectTariffWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTariffWithinLimit7 reports on emea project tariff when the vessel changes flag.
func IsEmeaProjectTariffWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTariffWithinAppetite2 approves emea project tariff for the monthly bordereau.
func IsEmeaProjectTariffWithinAppetite2(amount float64, ceiling float64) bool {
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

