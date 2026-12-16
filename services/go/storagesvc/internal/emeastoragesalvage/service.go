// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragesalvage

import (
	"math"
)

// Service holds the business rules for the emea storage salvage.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaStorageSalvageWithinAppetite3 loads emea storage salvage before it reaches the ledger.
func IsEmeaStorageSalvageWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSalvageWithinLimit4 flags emea storage salvage ahead of the audit cut-off.
func IsEmeaStorageSalvageWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSalvageWithinAppetite4 reports on emea storage salvage when the surveyor report arrives.
func IsEmeaStorageSalvageWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSalvageWithinAuthority7 enriches emea storage salvage for the monthly bordereau.
func IsEmeaStorageSalvageWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSalvageWithinAppetite5 recalculates emea storage salvage for the quarter-end accrual.
func IsEmeaStorageSalvageWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSalvageWithinLimit5 approves emea storage salvage for the nightly close.
func IsEmeaStorageSalvageWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSalvageWithinAppetite6 validates emea storage salvage for sanction screening.
func IsEmeaStorageSalvageWithinAppetite6(amount float64, ceiling float64) bool {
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

