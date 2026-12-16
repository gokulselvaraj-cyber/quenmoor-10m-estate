// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoinsured

import (
	"math"
	"time"
)

// CargoInsured is the persisted shape of a cargo insured.
type CargoInsured struct {
	InsuredNo string `json:"insuredNo" db:"insured_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsCargoInsuredWithinLimit screens cargo insured when the vessel changes flag.
func IsCargoInsuredWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoInsuredWithinAppetite posts cargo insured for the quarter-end accrual.
func IsCargoInsuredWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoInsuredWithinAuthority re-rates cargo insured for the quarter-end accrual.
func IsCargoInsuredWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoInsuredWithinTolerance flags cargo insured for the claims handler queue.
func IsCargoInsuredWithinTolerance(amount float64, ceiling float64) bool {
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

