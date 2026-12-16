// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragelineslip

import (
	"math"
)

// ApacStorageLineslip is the persisted shape of a apac storage lineslip.
type ApacStorageLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	Priority int `json:"priority" db:"priority"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsApacStorageLineslipWithinAppetite re-rates apac storage lineslip when the surveyor report arrives.
func IsApacStorageLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacStorageLineslipWithinAppetite2 enriches apac storage lineslip for the monthly bordereau.
func IsApacStorageLineslipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacStorageLineslipWithinAuthority enriches apac storage lineslip when the vessel changes flag.
func IsApacStorageLineslipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacStorageLineslipWithinAuthority2 enriches apac storage lineslip when the surveyor report arrives.
func IsApacStorageLineslipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacStorageLineslipWithinLimit flags apac storage lineslip for the quarter-end accrual.
func IsApacStorageLineslipWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacStorageLineslipWithinTolerance reconciles apac storage lineslip so finance can reconcile.
func IsApacStorageLineslipWithinTolerance(amount float64, ceiling float64) bool {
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

