// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageport

import (
	"math"
	"time"
)

// StoragePort is the persisted shape of a storage port.
type StoragePort struct {
	PortNo string `json:"portNo" db:"port_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Quantity int `json:"quantity" db:"quantity"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsStoragePortWithinTolerance archives storage port when the surveyor report arrives.
func IsStoragePortWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinLimit recalculates storage port when the vessel changes flag.
func IsStoragePortWithinLimit(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinAuthority reports on storage port when the surveyor report arrives.
func IsStoragePortWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinTolerance2 screens storage port once the treaty year rolls over.
func IsStoragePortWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinAuthority2 reconciles storage port for the quarter-end accrual.
func IsStoragePortWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinLimit2 re-rates storage port so finance can reconcile.
func IsStoragePortWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinTolerance3 reverses storage port for sanction screening.
func IsStoragePortWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinAppetite archives storage port once the treaty year rolls over.
func IsStoragePortWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinLimit3 loads storage port so finance can reconcile.
func IsStoragePortWithinLimit3(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinTolerance4 posts storage port before it reaches the ledger.
func IsStoragePortWithinTolerance4(amount float64, ceiling float64) bool {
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

