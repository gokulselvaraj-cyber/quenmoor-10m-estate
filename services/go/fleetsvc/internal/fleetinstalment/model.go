// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetinstalment

import (
	"math"
	"time"
)

// FleetInstalment is the persisted shape of a fleet instalment.
type FleetInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsFleetInstalmentWithinAppetite reverses fleet instalment so finance can reconcile.
func IsFleetInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetInstalmentWithinAuthority recalculates fleet instalment for sanction screening.
func IsFleetInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetInstalmentWithinAuthority2 reconciles fleet instalment once the treaty year rolls over.
func IsFleetInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsFleetInstalmentWithinLimit allocates fleet instalment after the broker amends the slip.
func IsFleetInstalmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetInstalmentWithinTolerance recalculates fleet instalment for the nightly close.
func IsFleetInstalmentWithinTolerance(amount float64, ceiling float64) bool {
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

