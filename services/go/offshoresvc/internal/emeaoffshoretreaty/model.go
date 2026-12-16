// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoretreaty

import (
	"math"
	"time"
)

// EmeaOffshoreTreaty is the persisted shape of a emea offshore treaty.
type EmeaOffshoreTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	Priority int `json:"priority" db:"priority"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsEmeaOffshoreTreatyWithinAuthority enriches emea offshore treaty for the claims handler queue.
func IsEmeaOffshoreTreatyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreTreatyWithinLimit reverses emea offshore treaty for sanction screening.
func IsEmeaOffshoreTreatyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreTreatyWithinLimit2 flags emea offshore treaty for the claims handler queue.
func IsEmeaOffshoreTreatyWithinLimit2(amount float64, ceiling float64) bool {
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

