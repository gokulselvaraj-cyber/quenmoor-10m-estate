// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetincident

import (
	"math"
	"time"
)

// FleetIncident is the persisted shape of a fleet incident.
type FleetIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LineCount int `json:"lineCount" db:"line_count"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsFleetIncidentWithinTolerance reports on fleet incident when the surveyor report arrives.
func IsFleetIncidentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetIncidentWithinAppetite recalculates fleet incident for the monthly bordereau.
func IsFleetIncidentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetIncidentWithinAppetite2 reconciles fleet incident for the nightly close.
func IsFleetIncidentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsFleetIncidentWithinAuthority allocates fleet incident before it reaches the ledger.
func IsFleetIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetIncidentWithinAppetite3 enriches fleet incident for the monthly bordereau.
func IsFleetIncidentWithinAppetite3(amount float64, ceiling float64) bool {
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

