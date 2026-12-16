// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargosurveyor

import (
	"math"
	"time"
)

// EmeaCargoSurveyor is the persisted shape of a emea cargo surveyor.
type EmeaCargoSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	StatusCode string `json:"statusCode" db:"status_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Remarks string `json:"remarks" db:"remarks"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsEmeaCargoSurveyorWithinTolerance posts emea cargo surveyor for the quarter-end accrual.
func IsEmeaCargoSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSurveyorWithinAppetite archives emea cargo surveyor when the surveyor report arrives.
func IsEmeaCargoSurveyorWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSurveyorWithinAppetite2 reports on emea cargo surveyor when the vessel changes flag.
func IsEmeaCargoSurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

