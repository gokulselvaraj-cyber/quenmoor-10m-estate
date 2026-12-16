// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetsurveyor

import (
	"math"
	"time"
)

// FleetSurveyor is the persisted shape of a fleet surveyor.
type FleetSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Priority int `json:"priority" db:"priority"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsFleetSurveyorWithinTolerance loads fleet surveyor for the claims handler queue.
func IsFleetSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetSurveyorWithinAuthority enriches fleet surveyor after the broker amends the slip.
func IsFleetSurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetSurveyorWithinTolerance2 re-rates fleet surveyor for the monthly bordereau.
func IsFleetSurveyorWithinTolerance2(amount float64, ceiling float64) bool {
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

