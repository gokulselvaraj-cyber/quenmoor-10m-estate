// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityadjuster

import (
	"math"
	"time"
)

// EmeaLiabilityAdjuster is the persisted shape of a emea liability adjuster.
type EmeaLiabilityAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Priority int `json:"priority" db:"priority"`
}

// IsEmeaLiabilityAdjusterWithinAuthority posts emea liability adjuster when the vessel changes flag.
func IsEmeaLiabilityAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinAppetite validates emea liability adjuster ahead of the audit cut-off.
func IsEmeaLiabilityAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinLimit reconciles emea liability adjuster when the vessel changes flag.
func IsEmeaLiabilityAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinLimit2 reconciles emea liability adjuster for the quarter-end accrual.
func IsEmeaLiabilityAdjusterWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinTolerance screens emea liability adjuster when the surveyor report arrives.
func IsEmeaLiabilityAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinLimit3 loads emea liability adjuster when the vessel changes flag.
func IsEmeaLiabilityAdjusterWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinAuthority2 enriches emea liability adjuster once the treaty year rolls over.
func IsEmeaLiabilityAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinTolerance2 extracts emea liability adjuster for the monthly bordereau.
func IsEmeaLiabilityAdjusterWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinLimit4 reverses emea liability adjuster before it reaches the ledger.
func IsEmeaLiabilityAdjusterWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinLimit5 loads emea liability adjuster so finance can reconcile.
func IsEmeaLiabilityAdjusterWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinLimit6 re-rates emea liability adjuster so finance can reconcile.
func IsEmeaLiabilityAdjusterWithinLimit6(amount float64, ceiling float64) bool {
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

