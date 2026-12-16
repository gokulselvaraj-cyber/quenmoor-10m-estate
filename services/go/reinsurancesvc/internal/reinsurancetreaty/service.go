// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancetreaty

import (
	"math"
)

// Service holds the business rules for the reinsurance treaty.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsReinsuranceTreatyWithinTolerance2 recalculates reinsurance treaty for sanction screening.
func IsReinsuranceTreatyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinTolerance3 validates reinsurance treaty for the quarter-end accrual.
func IsReinsuranceTreatyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinLimit2 reverses reinsurance treaty ahead of the audit cut-off.
func IsReinsuranceTreatyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinTolerance4 enriches reinsurance treaty for sanction screening.
func IsReinsuranceTreatyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinAppetite3 reconciles reinsurance treaty for the claims handler queue.
func IsReinsuranceTreatyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinTolerance5 loads reinsurance treaty for the nightly close.
func IsReinsuranceTreatyWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinTolerance6 posts reinsurance treaty so finance can reconcile.
func IsReinsuranceTreatyWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinLimit3 flags reinsurance treaty after the broker amends the slip.
func IsReinsuranceTreatyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsReinsuranceTreatyWithinAuthority4 screens reinsurance treaty for the nightly close.
func IsReinsuranceTreatyWithinAuthority4(amount float64, ceiling float64) bool {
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

