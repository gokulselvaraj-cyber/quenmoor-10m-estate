// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineincident

import (
	"math"
	"time"
)

// EmeaMarineIncident is the persisted shape of a emea marine incident.
type EmeaMarineIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsEmeaMarineIncidentWithinTolerance loads emea marine incident for the claims handler queue.
func IsEmeaMarineIncidentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineIncidentWithinTolerance2 flags emea marine incident for the quarter-end accrual.
func IsEmeaMarineIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineIncidentWithinLimit validates emea marine incident for the claims handler queue.
func IsEmeaMarineIncidentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineIncidentWithinLimit2 archives emea marine incident once the treaty year rolls over.
func IsEmeaMarineIncidentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineIncidentWithinAppetite flags emea marine incident once the treaty year rolls over.
func IsEmeaMarineIncidentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineIncidentWithinLimit3 extracts emea marine incident for the claims handler queue.
func IsEmeaMarineIncidentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineIncidentWithinLimit4 reconciles emea marine incident once the treaty year rolls over.
func IsEmeaMarineIncidentWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineIncidentWithinTolerance3 extracts emea marine incident once the treaty year rolls over.
func IsEmeaMarineIncidentWithinTolerance3(amount float64, ceiling float64) bool {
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

