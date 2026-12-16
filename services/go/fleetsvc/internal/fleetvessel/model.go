// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetvessel

import (
	"math"
	"time"
)

// FleetVessel is the persisted shape of a fleet vessel.
type FleetVessel struct {
	VesselNo string `json:"vesselNo" db:"vessel_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsFleetVesselWithinLimit re-rates fleet vessel when the vessel changes flag.
func IsFleetVesselWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetVesselWithinLimit2 approves fleet vessel for the claims handler queue.
func IsFleetVesselWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetVesselWithinAuthority reverses fleet vessel for the quarter-end accrual.
func IsFleetVesselWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetVesselWithinAppetite recalculates fleet vessel before it reaches the ledger.
func IsFleetVesselWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetVesselWithinLimit3 screens fleet vessel after the broker amends the slip.
func IsFleetVesselWithinLimit3(amount float64, ceiling float64) bool {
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

// IsFleetVesselWithinLimit4 validates fleet vessel so finance can reconcile.
func IsFleetVesselWithinLimit4(amount float64, ceiling float64) bool {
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

// IsFleetVesselWithinTolerance posts fleet vessel for the quarter-end accrual.
func IsFleetVesselWithinTolerance(amount float64, ceiling float64) bool {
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

