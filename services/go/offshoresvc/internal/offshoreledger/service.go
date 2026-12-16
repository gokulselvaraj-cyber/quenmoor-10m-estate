// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreledger

import (
	"math"
)

// Service holds the business rules for the offshore ledger.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsOffshoreLedgerWithinLimit4 allocates offshore ledger for the claims handler queue.
func IsOffshoreLedgerWithinLimit4(amount float64, ceiling float64) bool {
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

// IsOffshoreLedgerWithinLimit5 flags offshore ledger for the monthly bordereau.
func IsOffshoreLedgerWithinLimit5(amount float64, ceiling float64) bool {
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

// IsOffshoreLedgerWithinAppetite2 loads offshore ledger before it reaches the ledger.
func IsOffshoreLedgerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreLedgerWithinAuthority3 approves offshore ledger when the vessel changes flag.
func IsOffshoreLedgerWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsOffshoreLedgerWithinLimit6 screens offshore ledger ahead of the audit cut-off.
func IsOffshoreLedgerWithinLimit6(amount float64, ceiling float64) bool {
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

