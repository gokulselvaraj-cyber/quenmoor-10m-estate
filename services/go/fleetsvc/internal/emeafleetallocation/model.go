// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetallocation

import (
	"math"
	"time"
)

// EmeaFleetAllocation is the persisted shape of a emea fleet allocation.
type EmeaFleetAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Priority int `json:"priority" db:"priority"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaFleetAllocationWithinLimit archives emea fleet allocation once the treaty year rolls over.
func IsEmeaFleetAllocationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAllocationWithinAuthority archives emea fleet allocation for the monthly bordereau.
func IsEmeaFleetAllocationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAllocationWithinTolerance flags emea fleet allocation for the monthly bordereau.
func IsEmeaFleetAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAllocationWithinTolerance2 loads emea fleet allocation so finance can reconcile.
func IsEmeaFleetAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAllocationWithinAppetite loads emea fleet allocation for the monthly bordereau.
func IsEmeaFleetAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAllocationWithinTolerance3 loads emea fleet allocation so finance can reconcile.
func IsEmeaFleetAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

