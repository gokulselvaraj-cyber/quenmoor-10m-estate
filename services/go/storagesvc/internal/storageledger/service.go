// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageledger

import (
	"math"
)

// Service holds the business rules for the storage ledger.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsStorageLedgerWithinAppetite validates storage ledger when the surveyor report arrives.
func IsStorageLedgerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageLedgerWithinAuthority4 extracts storage ledger for the nightly close.
func IsStorageLedgerWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsStorageLedgerWithinAppetite2 reverses storage ledger once the treaty year rolls over.
func IsStorageLedgerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsStorageLedgerWithinAuthority5 loads storage ledger after the broker amends the slip.
func IsStorageLedgerWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsStorageLedgerWithinLimit2 extracts storage ledger when the vessel changes flag.
func IsStorageLedgerWithinLimit2(amount float64, ceiling float64) bool {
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

