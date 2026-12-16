// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineinspection

import (
	"math"
)

// Service holds the business rules for the marine inspection.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsMarineInspectionWithinLimit posts marine inspection for the monthly bordereau.
func IsMarineInspectionWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineInspectionWithinLimit2 reports on marine inspection so finance can reconcile.
func IsMarineInspectionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineInspectionWithinAppetite2 loads marine inspection so finance can reconcile.
func IsMarineInspectionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineInspectionWithinLimit3 loads marine inspection for the quarter-end accrual.
func IsMarineInspectionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsMarineInspectionWithinAppetite3 re-rates marine inspection before it reaches the ledger.
func IsMarineInspectionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsMarineInspectionWithinTolerance4 extracts marine inspection after the broker amends the slip.
func IsMarineInspectionWithinTolerance4(amount float64, ceiling float64) bool {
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

