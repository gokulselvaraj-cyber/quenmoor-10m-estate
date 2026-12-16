// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetsalvage

import (
	"math"
)

// ApacFleetSalvage is the persisted shape of a apac fleet salvage.
type ApacFleetSalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsApacFleetSalvageWithinLimit reports on apac fleet salvage once the treaty year rolls over.
func IsApacFleetSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacFleetSalvageWithinAuthority validates apac fleet salvage ahead of the audit cut-off.
func IsApacFleetSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacFleetSalvageWithinAppetite approves apac fleet salvage so finance can reconcile.
func IsApacFleetSalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacFleetSalvageWithinTolerance re-rates apac fleet salvage once the treaty year rolls over.
func IsApacFleetSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacFleetSalvageWithinLimit2 flags apac fleet salvage when the surveyor report arrives.
func IsApacFleetSalvageWithinLimit2(amount float64, ceiling float64) bool {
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

