// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandincident

import (
	"math"
	"time"
)

// EmeaInlandIncident is the persisted shape of a emea inland incident.
type EmeaInlandIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsEmeaInlandIncidentWithinAuthority screens emea inland incident when the surveyor report arrives.
func IsEmeaInlandIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandIncidentWithinLimit screens emea inland incident ahead of the audit cut-off.
func IsEmeaInlandIncidentWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaInlandIncidentWithinTolerance re-rates emea inland incident when the surveyor report arrives.
func IsEmeaInlandIncidentWithinTolerance(amount float64, ceiling float64) bool {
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

