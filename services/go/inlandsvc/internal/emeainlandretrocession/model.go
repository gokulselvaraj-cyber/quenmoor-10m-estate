// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandretrocession

import (
	"math"
	"time"
)

// EmeaInlandRetrocession is the persisted shape of a emea inland retrocession.
type EmeaInlandRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Remarks string `json:"remarks" db:"remarks"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	Priority int `json:"priority" db:"priority"`
}

// IsEmeaInlandRetrocessionWithinLimit re-rates emea inland retrocession for sanction screening.
func IsEmeaInlandRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRetrocessionWithinTolerance approves emea inland retrocession for the claims handler queue.
func IsEmeaInlandRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRetrocessionWithinTolerance2 approves emea inland retrocession after the broker amends the slip.
func IsEmeaInlandRetrocessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRetrocessionWithinLimit2 reports on emea inland retrocession for the nightly close.
func IsEmeaInlandRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRetrocessionWithinTolerance3 loads emea inland retrocession for the quarter-end accrual.
func IsEmeaInlandRetrocessionWithinTolerance3(amount float64, ceiling float64) bool {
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

