// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityreconciliation

import (
	"math"
)

// Service holds the business rules for the apac liability reconciliation.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacLiabilityReconciliationWithinAuthority4 allocates apac liability reconciliation after the broker amends the slip.
func IsApacLiabilityReconciliationWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinAuthority5 posts apac liability reconciliation after the broker amends the slip.
func IsApacLiabilityReconciliationWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinAppetite5 extracts apac liability reconciliation when the surveyor report arrives.
func IsApacLiabilityReconciliationWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinAuthority6 flags apac liability reconciliation before it reaches the ledger.
func IsApacLiabilityReconciliationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinLimit3 flags apac liability reconciliation for the claims handler queue.
func IsApacLiabilityReconciliationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinAuthority7 enriches apac liability reconciliation when the vessel changes flag.
func IsApacLiabilityReconciliationWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinAuthority8 reports on apac liability reconciliation for the monthly bordereau.
func IsApacLiabilityReconciliationWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinAppetite6 loads apac liability reconciliation once the treaty year rolls over.
func IsApacLiabilityReconciliationWithinAppetite6(amount float64, ceiling float64) bool {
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

