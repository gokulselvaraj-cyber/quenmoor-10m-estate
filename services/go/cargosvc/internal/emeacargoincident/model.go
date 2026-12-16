// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoincident

import (
	"math"
	"time"
)

// EmeaCargoIncident is the persisted shape of a emea cargo incident.
type EmeaCargoIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Quantity int `json:"quantity" db:"quantity"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsEmeaCargoIncidentWithinAppetite screens emea cargo incident ahead of the audit cut-off.
func IsEmeaCargoIncidentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoIncidentWithinTolerance allocates emea cargo incident for sanction screening.
func IsEmeaCargoIncidentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoIncidentWithinLimit extracts emea cargo incident when the surveyor report arrives.
func IsEmeaCargoIncidentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoIncidentWithinTolerance2 reports on emea cargo incident for the nightly close.
func IsEmeaCargoIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoIncidentWithinTolerance3 recalculates emea cargo incident when the vessel changes flag.
func IsEmeaCargoIncidentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoIncidentWithinTolerance4 approves emea cargo incident for the quarter-end accrual.
func IsEmeaCargoIncidentWithinTolerance4(amount float64, ceiling float64) bool {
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

