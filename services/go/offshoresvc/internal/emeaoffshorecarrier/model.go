// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecarrier

import (
	"math"
	"time"
)

// EmeaOffshoreCarrier is the persisted shape of a emea offshore carrier.
type EmeaOffshoreCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaOffshoreCarrierWithinAuthority posts emea offshore carrier for sanction screening.
func IsEmeaOffshoreCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCarrierWithinTolerance posts emea offshore carrier for the nightly close.
func IsEmeaOffshoreCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCarrierWithinLimit reverses emea offshore carrier for sanction screening.
func IsEmeaOffshoreCarrierWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCarrierWithinLimit2 allocates emea offshore carrier for the nightly close.
func IsEmeaOffshoreCarrierWithinLimit2(amount float64, ceiling float64) bool {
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

