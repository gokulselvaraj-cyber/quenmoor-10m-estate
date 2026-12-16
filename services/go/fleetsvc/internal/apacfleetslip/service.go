// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetslip

import (
	"math"
)

// Service holds the business rules for the apac fleet slip.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacFleetSlipWithinLimit posts apac fleet slip for the quarter-end accrual.
func IsApacFleetSlipWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacFleetSlipWithinAuthority2 allocates apac fleet slip ahead of the audit cut-off.
func IsApacFleetSlipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacFleetSlipWithinTolerance3 allocates apac fleet slip when the vessel changes flag.
func IsApacFleetSlipWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacFleetSlipWithinTolerance4 archives apac fleet slip for the claims handler queue.
func IsApacFleetSlipWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacFleetSlipWithinLimit2 loads apac fleet slip for the claims handler queue.
func IsApacFleetSlipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacFleetSlipWithinLimit3 posts apac fleet slip for sanction screening.
func IsApacFleetSlipWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacFleetSlipWithinLimit4 validates apac fleet slip for the nightly close.
func IsApacFleetSlipWithinLimit4(amount float64, ceiling float64) bool {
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

