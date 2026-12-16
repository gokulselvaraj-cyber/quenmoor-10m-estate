// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreincident

import (
	"math"
)

// EmeaOffshoreIncident is the persisted shape of a emea offshore incident.
type EmeaOffshoreIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsEmeaOffshoreIncidentWithinAppetite enriches emea offshore incident once the treaty year rolls over.
func IsEmeaOffshoreIncidentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreIncidentWithinLimit extracts emea offshore incident before it reaches the ledger.
func IsEmeaOffshoreIncidentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreIncidentWithinTolerance approves emea offshore incident ahead of the audit cut-off.
func IsEmeaOffshoreIncidentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreIncidentWithinAuthority allocates emea offshore incident after the broker amends the slip.
func IsEmeaOffshoreIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

