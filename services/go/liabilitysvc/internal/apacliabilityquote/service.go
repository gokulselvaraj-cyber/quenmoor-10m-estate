// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityquote

import (
	"math"
)

// Service holds the business rules for the apac liability quote.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacLiabilityQuoteWithinAuthority2 loads apac liability quote before it reaches the ledger.
func IsApacLiabilityQuoteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinTolerance2 archives apac liability quote for the claims handler queue.
func IsApacLiabilityQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinAppetite2 enriches apac liability quote for the monthly bordereau.
func IsApacLiabilityQuoteWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinAppetite3 enriches apac liability quote when the surveyor report arrives.
func IsApacLiabilityQuoteWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinAuthority3 recalculates apac liability quote after the broker amends the slip.
func IsApacLiabilityQuoteWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinLimit3 re-rates apac liability quote after the broker amends the slip.
func IsApacLiabilityQuoteWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinAuthority4 enriches apac liability quote once the treaty year rolls over.
func IsApacLiabilityQuoteWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinAuthority5 reverses apac liability quote for the quarter-end accrual.
func IsApacLiabilityQuoteWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinLimit4 archives apac liability quote before it reaches the ledger.
func IsApacLiabilityQuoteWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinAppetite4 archives apac liability quote when the surveyor report arrives.
func IsApacLiabilityQuoteWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinAppetite5 posts apac liability quote for the nightly close.
func IsApacLiabilityQuoteWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinTolerance3 reports on apac liability quote for the claims handler queue.
func IsApacLiabilityQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

