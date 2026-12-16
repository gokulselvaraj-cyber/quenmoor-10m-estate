// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagesurveyor

import (
	"math"
	"time"
)

// StorageSurveyor is the persisted shape of a storage surveyor.
type StorageSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsStorageSurveyorWithinTolerance reports on storage surveyor ahead of the audit cut-off.
func IsStorageSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageSurveyorWithinTolerance2 enriches storage surveyor for the quarter-end accrual.
func IsStorageSurveyorWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStorageSurveyorWithinAuthority approves storage surveyor so finance can reconcile.
func IsStorageSurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageSurveyorWithinTolerance3 archives storage surveyor for the monthly bordereau.
func IsStorageSurveyorWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsStorageSurveyorWithinTolerance4 recalculates storage surveyor when the vessel changes flag.
func IsStorageSurveyorWithinTolerance4(amount float64, ceiling float64) bool {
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

