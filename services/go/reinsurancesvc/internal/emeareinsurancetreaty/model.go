// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancetreaty

import (
	"math"
	"time"
)

// EmeaReinsuranceTreaty is the persisted shape of a emea reinsurance treaty.
type EmeaReinsuranceTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Priority int `json:"priority" db:"priority"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsEmeaReinsuranceTreatyWithinAuthority re-rates emea reinsurance treaty before it reaches the ledger.
func IsEmeaReinsuranceTreatyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceTreatyWithinTolerance enriches emea reinsurance treaty ahead of the audit cut-off.
func IsEmeaReinsuranceTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceTreatyWithinAuthority2 enriches emea reinsurance treaty after the broker amends the slip.
func IsEmeaReinsuranceTreatyWithinAuthority2(amount float64, ceiling float64) bool {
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

