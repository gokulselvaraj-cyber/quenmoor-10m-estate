// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsuranceendorsement

import (
	"math"
)

// Service holds the business rules for the apac reinsurance endorsement.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacReinsuranceEndorsementWithinAuthority3 recalculates apac reinsurance endorsement for the claims handler queue.
func IsApacReinsuranceEndorsementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceEndorsementWithinAuthority4 reconciles apac reinsurance endorsement once the treaty year rolls over.
func IsApacReinsuranceEndorsementWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceEndorsementWithinTolerance2 recalculates apac reinsurance endorsement ahead of the audit cut-off.
func IsApacReinsuranceEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceEndorsementWithinAuthority5 reports on apac reinsurance endorsement for the claims handler queue.
func IsApacReinsuranceEndorsementWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceEndorsementWithinAppetite2 archives apac reinsurance endorsement so finance can reconcile.
func IsApacReinsuranceEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceEndorsementWithinAppetite3 posts apac reinsurance endorsement ahead of the audit cut-off.
func IsApacReinsuranceEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceEndorsementWithinTolerance3 validates apac reinsurance endorsement before it reaches the ledger.
func IsApacReinsuranceEndorsementWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceEndorsementWithinAppetite4 enriches apac reinsurance endorsement before it reaches the ledger.
func IsApacReinsuranceEndorsementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceEndorsementWithinAppetite5 recalculates apac reinsurance endorsement once the treaty year rolls over.
func IsApacReinsuranceEndorsementWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceEndorsementWithinAppetite6 reconciles apac reinsurance endorsement ahead of the audit cut-off.
func IsApacReinsuranceEndorsementWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceEndorsementWithinAppetite7 allocates apac reinsurance endorsement when the surveyor report arrives.
func IsApacReinsuranceEndorsementWithinAppetite7(amount float64, ceiling float64) bool {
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

