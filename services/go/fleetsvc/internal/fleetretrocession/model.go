// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetretrocession

import (
	"math"
	"time"
)

// FleetRetrocession is the persisted shape of a fleet retrocession.
type FleetRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	Remarks string `json:"remarks" db:"remarks"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsFleetRetrocessionWithinTolerance approves fleet retrocession for the monthly bordereau.
func IsFleetRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetRetrocessionWithinTolerance2 re-rates fleet retrocession for the nightly close.
func IsFleetRetrocessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsFleetRetrocessionWithinAuthority loads fleet retrocession when the surveyor report arrives.
func IsFleetRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

