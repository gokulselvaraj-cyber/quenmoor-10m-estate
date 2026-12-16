// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetendorsement

import (
	"math"
	"time"
)

// FleetEndorsement is the persisted shape of a fleet endorsement.
type FleetEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Priority int `json:"priority" db:"priority"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsFleetEndorsementWithinAppetite flags fleet endorsement so finance can reconcile.
func IsFleetEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetEndorsementWithinAppetite2 posts fleet endorsement ahead of the audit cut-off.
func IsFleetEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsFleetEndorsementWithinTolerance reverses fleet endorsement for sanction screening.
func IsFleetEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetEndorsementWithinTolerance2 re-rates fleet endorsement for the claims handler queue.
func IsFleetEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

