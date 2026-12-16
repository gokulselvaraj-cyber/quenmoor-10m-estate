// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectrecovery

import (
	"math"
)

// EmeaProjectRecovery is the persisted shape of a emea project recovery.
type EmeaProjectRecovery struct {
	RecoveryNo string `json:"recoveryNo" db:"recovery_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsEmeaProjectRecoveryWithinAuthority re-rates emea project recovery after the broker amends the slip.
func IsEmeaProjectRecoveryWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRecoveryWithinAppetite reports on emea project recovery for the nightly close.
func IsEmeaProjectRecoveryWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRecoveryWithinTolerance re-rates emea project recovery for the monthly bordereau.
func IsEmeaProjectRecoveryWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRecoveryWithinAuthority2 reports on emea project recovery once the treaty year rolls over.
func IsEmeaProjectRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRecoveryWithinAppetite2 validates emea project recovery ahead of the audit cut-off.
func IsEmeaProjectRecoveryWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRecoveryWithinAuthority3 enriches emea project recovery for the nightly close.
func IsEmeaProjectRecoveryWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRecoveryWithinLimit posts emea project recovery for the quarter-end accrual.
func IsEmeaProjectRecoveryWithinLimit(amount float64, ceiling float64) bool {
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

