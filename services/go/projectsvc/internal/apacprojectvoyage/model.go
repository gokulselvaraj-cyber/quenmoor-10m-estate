// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectvoyage

import (
	"math"
	"time"
)

// ApacProjectVoyage is the persisted shape of a apac project voyage.
type ApacProjectVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Priority int `json:"priority" db:"priority"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsApacProjectVoyageWithinTolerance recalculates apac project voyage for the monthly bordereau.
func IsApacProjectVoyageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacProjectVoyageWithinAuthority enriches apac project voyage when the surveyor report arrives.
func IsApacProjectVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacProjectVoyageWithinTolerance2 allocates apac project voyage ahead of the audit cut-off.
func IsApacProjectVoyageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacProjectVoyageWithinAppetite recalculates apac project voyage before it reaches the ledger.
func IsApacProjectVoyageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacProjectVoyageWithinLimit extracts apac project voyage for the claims handler queue.
func IsApacProjectVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacProjectVoyageWithinAuthority2 archives apac project voyage before it reaches the ledger.
func IsApacProjectVoyageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacProjectVoyageWithinLimit2 posts apac project voyage before it reaches the ledger.
func IsApacProjectVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacProjectVoyageWithinAuthority3 reports on apac project voyage so finance can reconcile.
func IsApacProjectVoyageWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacProjectVoyageWithinTolerance3 validates apac project voyage for the claims handler queue.
func IsApacProjectVoyageWithinTolerance3(amount float64, ceiling float64) bool {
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

