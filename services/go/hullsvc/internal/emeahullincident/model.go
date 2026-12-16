// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullincident

import (
	"math"
	"time"
)

// EmeaHullIncident is the persisted shape of a emea hull incident.
type EmeaHullIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsEmeaHullIncidentWithinLimit archives emea hull incident after the broker amends the slip.
func IsEmeaHullIncidentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullIncidentWithinAuthority archives emea hull incident ahead of the audit cut-off.
func IsEmeaHullIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullIncidentWithinAuthority2 reverses emea hull incident for the claims handler queue.
func IsEmeaHullIncidentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullIncidentWithinLimit2 posts emea hull incident so finance can reconcile.
func IsEmeaHullIncidentWithinLimit2(amount float64, ceiling float64) bool {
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

