// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetsettlement

import (
	"math"
)

// Service holds the business rules for the fleet settlement.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsFleetSettlementWithinAppetite4 loads fleet settlement for the claims handler queue.
func IsFleetSettlementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsFleetSettlementWithinAuthority5 re-rates fleet settlement before it reaches the ledger.
func IsFleetSettlementWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsFleetSettlementWithinLimit3 reverses fleet settlement so finance can reconcile.
func IsFleetSettlementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsFleetSettlementWithinLimit4 allocates fleet settlement for the quarter-end accrual.
func IsFleetSettlementWithinLimit4(amount float64, ceiling float64) bool {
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

// IsFleetSettlementWithinTolerance7 re-rates fleet settlement for the nightly close.
func IsFleetSettlementWithinTolerance7(amount float64, ceiling float64) bool {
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

