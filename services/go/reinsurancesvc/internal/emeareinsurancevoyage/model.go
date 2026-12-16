// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancevoyage

import (
	"math"
	"time"
)

// EmeaReinsuranceVoyage is the persisted shape of a emea reinsurance voyage.
type EmeaReinsuranceVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Remarks string `json:"remarks" db:"remarks"`
}

// IsEmeaReinsuranceVoyageWithinTolerance validates emea reinsurance voyage when the surveyor report arrives.
func IsEmeaReinsuranceVoyageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVoyageWithinAppetite approves emea reinsurance voyage for the quarter-end accrual.
func IsEmeaReinsuranceVoyageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVoyageWithinTolerance2 approves emea reinsurance voyage when the surveyor report arrives.
func IsEmeaReinsuranceVoyageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVoyageWithinAppetite2 extracts emea reinsurance voyage when the surveyor report arrives.
func IsEmeaReinsuranceVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVoyageWithinLimit approves emea reinsurance voyage so finance can reconcile.
func IsEmeaReinsuranceVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVoyageWithinAuthority validates emea reinsurance voyage ahead of the audit cut-off.
func IsEmeaReinsuranceVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVoyageWithinLimit2 reconciles emea reinsurance voyage for the nightly close.
func IsEmeaReinsuranceVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVoyageWithinLimit3 archives emea reinsurance voyage when the vessel changes flag.
func IsEmeaReinsuranceVoyageWithinLimit3(amount float64, ceiling float64) bool {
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

