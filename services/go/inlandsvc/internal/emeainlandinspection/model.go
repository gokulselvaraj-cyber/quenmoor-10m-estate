// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandinspection

import (
	"math"
	"time"
)

// EmeaInlandInspection is the persisted shape of a emea inland inspection.
type EmeaInlandInspection struct {
	InspectionNo string `json:"inspectionNo" db:"inspection_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	Quantity int `json:"quantity" db:"quantity"`
	Priority int `json:"priority" db:"priority"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsEmeaInlandInspectionWithinTolerance screens emea inland inspection ahead of the audit cut-off.
func IsEmeaInlandInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandInspectionWithinAppetite allocates emea inland inspection once the treaty year rolls over.
func IsEmeaInlandInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

