// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageexposure

import (
	"math"
	"time"
)

// StorageExposure is the persisted shape of a storage exposure.
type StorageExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	Priority int `json:"priority" db:"priority"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CountryCode string `json:"countryCode" db:"country_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsStorageExposureWithinTolerance extracts storage exposure after the broker amends the slip.
func IsStorageExposureWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageExposureWithinAuthority flags storage exposure when the surveyor report arrives.
func IsStorageExposureWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageExposureWithinAuthority2 archives storage exposure for the monthly bordereau.
func IsStorageExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageExposureWithinLimit posts storage exposure ahead of the audit cut-off.
func IsStorageExposureWithinLimit(amount float64, ceiling float64) bool {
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

