// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorerecovery

import (
	"math"
)

// Service holds the business rules for the apac offshore recovery.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacOffshoreRecoveryWithinAppetite4 reverses apac offshore recovery once the treaty year rolls over.
func IsApacOffshoreRecoveryWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacOffshoreRecoveryWithinTolerance6 posts apac offshore recovery so finance can reconcile.
func IsApacOffshoreRecoveryWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsApacOffshoreRecoveryWithinLimit4 archives apac offshore recovery for the quarter-end accrual.
func IsApacOffshoreRecoveryWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacOffshoreRecoveryWithinLimit5 allocates apac offshore recovery for the nightly close.
func IsApacOffshoreRecoveryWithinLimit5(amount float64, ceiling float64) bool {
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

// IsApacOffshoreRecoveryWithinTolerance7 enriches apac offshore recovery so finance can reconcile.
func IsApacOffshoreRecoveryWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsApacOffshoreRecoveryWithinTolerance8 recalculates apac offshore recovery once the treaty year rolls over.
func IsApacOffshoreRecoveryWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsApacOffshoreRecoveryWithinLimit6 archives apac offshore recovery for the nightly close.
func IsApacOffshoreRecoveryWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacOffshoreRecoveryWithinTolerance9 posts apac offshore recovery when the vessel changes flag.
func IsApacOffshoreRecoveryWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsApacOffshoreRecoveryWithinAuthority2 reconciles apac offshore recovery for the claims handler queue.
func IsApacOffshoreRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

