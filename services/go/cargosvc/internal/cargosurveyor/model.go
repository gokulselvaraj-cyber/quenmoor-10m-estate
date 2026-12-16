// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargosurveyor

import (
	"math"
	"time"
)

// CargoSurveyor is the persisted shape of a cargo surveyor.
type CargoSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsCargoSurveyorWithinLimit approves cargo surveyor for the monthly bordereau.
func IsCargoSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoSurveyorWithinTolerance posts cargo surveyor for the nightly close.
func IsCargoSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

