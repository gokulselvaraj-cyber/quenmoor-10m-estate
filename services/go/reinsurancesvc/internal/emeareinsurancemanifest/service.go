// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancemanifest

import (
	"math"
)

// Service holds the business rules for the emea reinsurance manifest.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaReinsuranceManifestWithinAppetite3 extracts emea reinsurance manifest for sanction screening.
func IsEmeaReinsuranceManifestWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceManifestWithinLimit3 archives emea reinsurance manifest for the monthly bordereau.
func IsEmeaReinsuranceManifestWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceManifestWithinAppetite4 posts emea reinsurance manifest so finance can reconcile.
func IsEmeaReinsuranceManifestWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceManifestWithinTolerance3 validates emea reinsurance manifest for the quarter-end accrual.
func IsEmeaReinsuranceManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

