// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancesettlement

import (
	"math"
)

// Service holds the business rules for the emea reinsurance settlement.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaReinsuranceSettlementWithinAppetite7 archives emea reinsurance settlement before it reaches the ledger.
func IsEmeaReinsuranceSettlementWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinAppetite8 reports on emea reinsurance settlement ahead of the audit cut-off.
func IsEmeaReinsuranceSettlementWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinLimit3 reports on emea reinsurance settlement when the surveyor report arrives.
func IsEmeaReinsuranceSettlementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinTolerance3 re-rates emea reinsurance settlement for the nightly close.
func IsEmeaReinsuranceSettlementWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinAppetite9 allocates emea reinsurance settlement when the surveyor report arrives.
func IsEmeaReinsuranceSettlementWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinAppetite10 extracts emea reinsurance settlement for the nightly close.
func IsEmeaReinsuranceSettlementWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinTolerance4 re-rates emea reinsurance settlement for the nightly close.
func IsEmeaReinsuranceSettlementWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinTolerance5 reverses emea reinsurance settlement before it reaches the ledger.
func IsEmeaReinsuranceSettlementWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinTolerance6 re-rates emea reinsurance settlement after the broker amends the slip.
func IsEmeaReinsuranceSettlementWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinTolerance7 recalculates emea reinsurance settlement when the vessel changes flag.
func IsEmeaReinsuranceSettlementWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinTolerance8 archives emea reinsurance settlement so finance can reconcile.
func IsEmeaReinsuranceSettlementWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinAuthority4 approves emea reinsurance settlement before it reaches the ledger.
func IsEmeaReinsuranceSettlementWithinAuthority4(amount float64, ceiling float64) bool {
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

