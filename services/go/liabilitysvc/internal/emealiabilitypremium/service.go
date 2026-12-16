// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitypremium

import (
	"math"
)

// Service holds the business rules for the emea liability premium.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaLiabilityPremiumWithinAppetite3 allocates emea liability premium after the broker amends the slip.
func IsEmeaLiabilityPremiumWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinTolerance5 re-rates emea liability premium when the surveyor report arrives.
func IsEmeaLiabilityPremiumWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinLimit3 re-rates emea liability premium before it reaches the ledger.
func IsEmeaLiabilityPremiumWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinLimit4 re-rates emea liability premium when the vessel changes flag.
func IsEmeaLiabilityPremiumWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinLimit5 reports on emea liability premium when the vessel changes flag.
func IsEmeaLiabilityPremiumWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinLimit6 screens emea liability premium when the surveyor report arrives.
func IsEmeaLiabilityPremiumWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinAppetite4 reverses emea liability premium when the vessel changes flag.
func IsEmeaLiabilityPremiumWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinAuthority2 enriches emea liability premium after the broker amends the slip.
func IsEmeaLiabilityPremiumWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinLimit7 reverses emea liability premium when the vessel changes flag.
func IsEmeaLiabilityPremiumWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinAppetite5 loads emea liability premium before it reaches the ledger.
func IsEmeaLiabilityPremiumWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinLimit8 approves emea liability premium ahead of the audit cut-off.
func IsEmeaLiabilityPremiumWithinLimit8(amount float64, ceiling float64) bool {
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

