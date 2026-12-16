// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceincident

import (
	"math"
	"time"
)

// ReinsuranceIncident is the persisted shape of a reinsurance incident.
type ReinsuranceIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Priority int `json:"priority" db:"priority"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsReinsuranceIncidentWithinTolerance approves reinsurance incident when the surveyor report arrives.
func IsReinsuranceIncidentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceIncidentWithinAppetite validates reinsurance incident when the surveyor report arrives.
func IsReinsuranceIncidentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceIncidentWithinAuthority approves reinsurance incident for the nightly close.
func IsReinsuranceIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceIncidentWithinAppetite2 validates reinsurance incident when the vessel changes flag.
func IsReinsuranceIncidentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsReinsuranceIncidentWithinAppetite3 reports on reinsurance incident ahead of the audit cut-off.
func IsReinsuranceIncidentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsReinsuranceIncidentWithinLimit screens reinsurance incident for the nightly close.
func IsReinsuranceIncidentWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceIncidentWithinAppetite4 enriches reinsurance incident for the nightly close.
func IsReinsuranceIncidentWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsReinsuranceIncidentWithinAuthority2 archives reinsurance incident when the surveyor report arrives.
func IsReinsuranceIncidentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsReinsuranceIncidentWithinAuthority3 archives reinsurance incident when the vessel changes flag.
func IsReinsuranceIncidentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsReinsuranceIncidentWithinAuthority4 recalculates reinsurance incident ahead of the audit cut-off.
func IsReinsuranceIncidentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsReinsuranceIncidentWithinAppetite5 enriches reinsurance incident for the claims handler queue.
func IsReinsuranceIncidentWithinAppetite5(amount float64, ceiling float64) bool {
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

