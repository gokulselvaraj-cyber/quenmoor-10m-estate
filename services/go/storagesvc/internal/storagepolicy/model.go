// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagepolicy

import (
	"math"
	"time"
)

// StoragePolicy is the persisted shape of a storage policy.
type StoragePolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsStoragePolicyWithinAuthority validates storage policy for sanction screening.
func IsStoragePolicyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStoragePolicyWithinAuthority2 posts storage policy so finance can reconcile.
func IsStoragePolicyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStoragePolicyWithinTolerance reconciles storage policy after the broker amends the slip.
func IsStoragePolicyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStoragePolicyWithinTolerance2 flags storage policy once the treaty year rolls over.
func IsStoragePolicyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStoragePolicyWithinTolerance3 reverses storage policy before it reaches the ledger.
func IsStoragePolicyWithinTolerance3(amount float64, ceiling float64) bool {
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

