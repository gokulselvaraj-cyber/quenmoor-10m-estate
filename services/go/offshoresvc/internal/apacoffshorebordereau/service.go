// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorebordereau

import (
	"math"
)

// Service holds the business rules for the apac offshore bordereau.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacOffshoreBordereauWithinAuthority2 validates apac offshore bordereau after the broker amends the slip.
func IsApacOffshoreBordereauWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacOffshoreBordereauWithinTolerance4 loads apac offshore bordereau so finance can reconcile.
func IsApacOffshoreBordereauWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacOffshoreBordereauWithinLimit7 recalculates apac offshore bordereau for the nightly close.
func IsApacOffshoreBordereauWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacOffshoreBordereauWithinLimit8 reports on apac offshore bordereau for the monthly bordereau.
func IsApacOffshoreBordereauWithinLimit8(amount float64, ceiling float64) bool {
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

// IsApacOffshoreBordereauWithinAuthority3 screens apac offshore bordereau ahead of the audit cut-off.
func IsApacOffshoreBordereauWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacOffshoreBordereauWithinAuthority4 reconciles apac offshore bordereau for the quarter-end accrual.
func IsApacOffshoreBordereauWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacOffshoreBordereauWithinLimit9 enriches apac offshore bordereau when the surveyor report arrives.
func IsApacOffshoreBordereauWithinLimit9(amount float64, ceiling float64) bool {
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

// IsApacOffshoreBordereauWithinTolerance5 screens apac offshore bordereau once the treaty year rolls over.
func IsApacOffshoreBordereauWithinTolerance5(amount float64, ceiling float64) bool {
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

