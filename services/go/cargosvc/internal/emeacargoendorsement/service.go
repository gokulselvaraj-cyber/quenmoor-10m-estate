// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoendorsement

import (
	"math"
)

// Service holds the business rules for the emea cargo endorsement.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaCargoEndorsementWithinAppetite4 recalculates emea cargo endorsement so finance can reconcile.
func IsEmeaCargoEndorsementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoEndorsementWithinTolerance4 recalculates emea cargo endorsement ahead of the audit cut-off.
func IsEmeaCargoEndorsementWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoEndorsementWithinLimit3 reconciles emea cargo endorsement once the treaty year rolls over.
func IsEmeaCargoEndorsementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoEndorsementWithinTolerance5 reconciles emea cargo endorsement for sanction screening.
func IsEmeaCargoEndorsementWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaCargoEndorsementWithinAppetite5 re-rates emea cargo endorsement when the surveyor report arrives.
func IsEmeaCargoEndorsementWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaCargoEndorsementWithinAppetite6 recalculates emea cargo endorsement for the nightly close.
func IsEmeaCargoEndorsementWithinAppetite6(amount float64, ceiling float64) bool {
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

