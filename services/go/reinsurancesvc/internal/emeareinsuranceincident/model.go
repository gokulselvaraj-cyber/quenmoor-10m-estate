// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceincident

import (
	"math"
)

// EmeaReinsuranceIncident is the persisted shape of a emea reinsurance incident.
type EmeaReinsuranceIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Remarks string `json:"remarks" db:"remarks"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsEmeaReinsuranceIncidentWithinAppetite archives emea reinsurance incident when the surveyor report arrives.
func IsEmeaReinsuranceIncidentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceIncidentWithinAuthority enriches emea reinsurance incident once the treaty year rolls over.
func IsEmeaReinsuranceIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceIncidentWithinAppetite2 enriches emea reinsurance incident when the vessel changes flag.
func IsEmeaReinsuranceIncidentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceIncidentWithinLimit enriches emea reinsurance incident so finance can reconcile.
func IsEmeaReinsuranceIncidentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceIncidentWithinLimit2 posts emea reinsurance incident ahead of the audit cut-off.
func IsEmeaReinsuranceIncidentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceIncidentWithinAppetite3 recalculates emea reinsurance incident for the claims handler queue.
func IsEmeaReinsuranceIncidentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceIncidentWithinTolerance recalculates emea reinsurance incident for sanction screening.
func IsEmeaReinsuranceIncidentWithinTolerance(amount float64, ceiling float64) bool {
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

