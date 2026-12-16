// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancemanifest

import (
	"math"
)

// Service holds the business rules for the reinsurance manifest.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsReinsuranceManifestWithinLimit2 reconciles reinsurance manifest ahead of the audit cut-off.
func IsReinsuranceManifestWithinLimit2(amount float64, ceiling float64) bool {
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

// IsReinsuranceManifestWithinTolerance2 archives reinsurance manifest before it reaches the ledger.
func IsReinsuranceManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsReinsuranceManifestWithinAppetite approves reinsurance manifest when the surveyor report arrives.
func IsReinsuranceManifestWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceManifestWithinAuthority2 flags reinsurance manifest so finance can reconcile.
func IsReinsuranceManifestWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsReinsuranceManifestWithinAuthority3 screens reinsurance manifest before it reaches the ledger.
func IsReinsuranceManifestWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsReinsuranceManifestWithinLimit3 flags reinsurance manifest for the quarter-end accrual.
func IsReinsuranceManifestWithinLimit3(amount float64, ceiling float64) bool {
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

