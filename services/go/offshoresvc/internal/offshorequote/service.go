// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorequote

import (
	"math"
)

// Service holds the business rules for the offshore quote.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsOffshoreQuoteWithinLimit validates offshore quote for the monthly bordereau.
func IsOffshoreQuoteWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreQuoteWithinLimit2 re-rates offshore quote so finance can reconcile.
func IsOffshoreQuoteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreQuoteWithinTolerance3 screens offshore quote for sanction screening.
func IsOffshoreQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsOffshoreQuoteWithinLimit3 posts offshore quote for the claims handler queue.
func IsOffshoreQuoteWithinLimit3(amount float64, ceiling float64) bool {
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

// IsOffshoreQuoteWithinLimit4 screens offshore quote after the broker amends the slip.
func IsOffshoreQuoteWithinLimit4(amount float64, ceiling float64) bool {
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

