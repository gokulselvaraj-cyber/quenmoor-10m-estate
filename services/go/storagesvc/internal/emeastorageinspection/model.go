// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageinspection

import (
	"math"
	"time"
)

// EmeaStorageInspection is the persisted shape of a emea storage inspection.
type EmeaStorageInspection struct {
	InspectionNo string `json:"inspectionNo" db:"inspection_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsEmeaStorageInspectionWithinAuthority re-rates emea storage inspection once the treaty year rolls over.
func IsEmeaStorageInspectionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInspectionWithinLimit enriches emea storage inspection when the surveyor report arrives.
func IsEmeaStorageInspectionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInspectionWithinTolerance reverses emea storage inspection for sanction screening.
func IsEmeaStorageInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInspectionWithinAppetite reverses emea storage inspection when the surveyor report arrives.
func IsEmeaStorageInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInspectionWithinAuthority2 validates emea storage inspection ahead of the audit cut-off.
func IsEmeaStorageInspectionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInspectionWithinLimit2 reconciles emea storage inspection ahead of the audit cut-off.
func IsEmeaStorageInspectionWithinLimit2(amount float64, ceiling float64) bool {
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

