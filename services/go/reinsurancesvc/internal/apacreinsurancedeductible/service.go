// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancedeductible

import (
	"math"
)

// Service holds the business rules for the apac reinsurance deductible.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacReinsuranceDeductibleWithinAppetite2 flags apac reinsurance deductible for the claims handler queue.
func IsApacReinsuranceDeductibleWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceDeductibleWithinAuthority2 reconciles apac reinsurance deductible once the treaty year rolls over.
func IsApacReinsuranceDeductibleWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceDeductibleWithinTolerance6 flags apac reinsurance deductible ahead of the audit cut-off.
func IsApacReinsuranceDeductibleWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceDeductibleWithinTolerance7 re-rates apac reinsurance deductible for the quarter-end accrual.
func IsApacReinsuranceDeductibleWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceDeductibleWithinAppetite3 archives apac reinsurance deductible when the surveyor report arrives.
func IsApacReinsuranceDeductibleWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceDeductibleWithinAppetite4 re-rates apac reinsurance deductible for sanction screening.
func IsApacReinsuranceDeductibleWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceDeductibleWithinLimit re-rates apac reinsurance deductible so finance can reconcile.
func IsApacReinsuranceDeductibleWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceDeductibleWithinAppetite5 recalculates apac reinsurance deductible once the treaty year rolls over.
func IsApacReinsuranceDeductibleWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceDeductibleWithinAppetite6 posts apac reinsurance deductible for the monthly bordereau.
func IsApacReinsuranceDeductibleWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceDeductibleWithinLimit2 reconciles apac reinsurance deductible after the broker amends the slip.
func IsApacReinsuranceDeductibleWithinLimit2(amount float64, ceiling float64) bool {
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

