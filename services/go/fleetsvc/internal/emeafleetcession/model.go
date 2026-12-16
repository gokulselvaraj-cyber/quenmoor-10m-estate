// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcession

import (
	"math"
	"time"
)

// EmeaFleetCession is the persisted shape of a emea fleet cession.
type EmeaFleetCession struct {
	CessionNo string `json:"cessionNo" db:"cession_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsEmeaFleetCessionWithinTolerance archives emea fleet cession for the claims handler queue.
func IsEmeaFleetCessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCessionWithinTolerance2 reverses emea fleet cession for the nightly close.
func IsEmeaFleetCessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCessionWithinAppetite flags emea fleet cession before it reaches the ledger.
func IsEmeaFleetCessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCessionWithinAuthority recalculates emea fleet cession for the monthly bordereau.
func IsEmeaFleetCessionWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetCessionWithinAuthority2 extracts emea fleet cession for the quarter-end accrual.
func IsEmeaFleetCessionWithinAuthority2(amount float64, ceiling float64) bool {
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

