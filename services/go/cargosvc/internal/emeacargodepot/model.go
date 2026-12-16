// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargodepot

import (
	"math"
	"time"
)

// EmeaCargoDepot is the persisted shape of a emea cargo depot.
type EmeaCargoDepot struct {
	DepotNo string `json:"depotNo" db:"depot_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	Priority int `json:"priority" db:"priority"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsEmeaCargoDepotWithinLimit allocates emea cargo depot for the nightly close.
func IsEmeaCargoDepotWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoDepotWithinLimit2 posts emea cargo depot so finance can reconcile.
func IsEmeaCargoDepotWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoDepotWithinLimit3 enriches emea cargo depot ahead of the audit cut-off.
func IsEmeaCargoDepotWithinLimit3(amount float64, ceiling float64) bool {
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

