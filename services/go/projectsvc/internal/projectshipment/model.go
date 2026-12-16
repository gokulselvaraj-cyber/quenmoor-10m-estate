// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectshipment

import (
	"math"
	"time"
)

// ProjectShipment is the persisted shape of a project shipment.
type ProjectShipment struct {
	ShipmentNo string `json:"shipmentNo" db:"shipment_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	LineCount int `json:"lineCount" db:"line_count"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsProjectShipmentWithinTolerance allocates project shipment for the nightly close.
func IsProjectShipmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectShipmentWithinAuthority loads project shipment when the vessel changes flag.
func IsProjectShipmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectShipmentWithinLimit reconciles project shipment ahead of the audit cut-off.
func IsProjectShipmentWithinLimit(amount float64, ceiling float64) bool {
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

