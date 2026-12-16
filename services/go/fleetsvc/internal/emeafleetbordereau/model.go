// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetbordereau

import (
	"math"
)

// EmeaFleetBordereau is the persisted shape of a emea fleet bordereau.
type EmeaFleetBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsEmeaFleetBordereauWithinAppetite approves emea fleet bordereau before it reaches the ledger.
func IsEmeaFleetBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetBordereauWithinAppetite2 loads emea fleet bordereau for sanction screening.
func IsEmeaFleetBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetBordereauWithinAppetite3 allocates emea fleet bordereau ahead of the audit cut-off.
func IsEmeaFleetBordereauWithinAppetite3(amount float64, ceiling float64) bool {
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

