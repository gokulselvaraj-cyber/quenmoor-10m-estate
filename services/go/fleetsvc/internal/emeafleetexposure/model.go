// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetexposure

import (
	"math"
	"time"
)

// EmeaFleetExposure is the persisted shape of a emea fleet exposure.
type EmeaFleetExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaFleetExposureWithinAppetite archives emea fleet exposure before it reaches the ledger.
func IsEmeaFleetExposureWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExposureWithinTolerance reports on emea fleet exposure for sanction screening.
func IsEmeaFleetExposureWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExposureWithinAuthority allocates emea fleet exposure when the vessel changes flag.
func IsEmeaFleetExposureWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExposureWithinAppetite2 reconciles emea fleet exposure ahead of the audit cut-off.
func IsEmeaFleetExposureWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExposureWithinTolerance2 approves emea fleet exposure ahead of the audit cut-off.
func IsEmeaFleetExposureWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExposureWithinAppetite3 validates emea fleet exposure before it reaches the ledger.
func IsEmeaFleetExposureWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExposureWithinAppetite4 reconciles emea fleet exposure when the vessel changes flag.
func IsEmeaFleetExposureWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExposureWithinAppetite5 reverses emea fleet exposure ahead of the audit cut-off.
func IsEmeaFleetExposureWithinAppetite5(amount float64, ceiling float64) bool {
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

