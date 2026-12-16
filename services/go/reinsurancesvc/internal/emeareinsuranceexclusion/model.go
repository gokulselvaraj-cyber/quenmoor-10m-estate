// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceexclusion

import (
	"math"
	"time"
)

// EmeaReinsuranceExclusion is the persisted shape of a emea reinsurance exclusion.
type EmeaReinsuranceExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsEmeaReinsuranceExclusionWithinTolerance enriches emea reinsurance exclusion for sanction screening.
func IsEmeaReinsuranceExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExclusionWithinAuthority allocates emea reinsurance exclusion so finance can reconcile.
func IsEmeaReinsuranceExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExclusionWithinTolerance2 enriches emea reinsurance exclusion after the broker amends the slip.
func IsEmeaReinsuranceExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExclusionWithinTolerance3 extracts emea reinsurance exclusion so finance can reconcile.
func IsEmeaReinsuranceExclusionWithinTolerance3(amount float64, ceiling float64) bool {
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

