// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancesurveyor

import (
	"math"
	"time"
)

// EmeaReinsuranceSurveyor is the persisted shape of a emea reinsurance surveyor.
type EmeaReinsuranceSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CountryCode string `json:"countryCode" db:"country_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsEmeaReinsuranceSurveyorWithinAuthority posts emea reinsurance surveyor before it reaches the ledger.
func IsEmeaReinsuranceSurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSurveyorWithinAuthority2 loads emea reinsurance surveyor before it reaches the ledger.
func IsEmeaReinsuranceSurveyorWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSurveyorWithinLimit approves emea reinsurance surveyor for the nightly close.
func IsEmeaReinsuranceSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSurveyorWithinTolerance loads emea reinsurance surveyor when the vessel changes flag.
func IsEmeaReinsuranceSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

