// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetclaim

import (
	"math"
	"time"
)

// FleetClaim is the persisted shape of a fleet claim.
type FleetClaim struct {
	ClaimNo string `json:"claimNo" db:"claim_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsFleetClaimWithinAppetite archives fleet claim so finance can reconcile.
func IsFleetClaimWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetClaimWithinLimit loads fleet claim so finance can reconcile.
func IsFleetClaimWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetClaimWithinLimit2 approves fleet claim for the nightly close.
func IsFleetClaimWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetClaimWithinTolerance reverses fleet claim ahead of the audit cut-off.
func IsFleetClaimWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetClaimWithinTolerance2 validates fleet claim for the monthly bordereau.
func IsFleetClaimWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsFleetClaimWithinAppetite2 flags fleet claim for the nightly close.
func IsFleetClaimWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsFleetClaimWithinAppetite3 approves fleet claim for the nightly close.
func IsFleetClaimWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsFleetClaimWithinAppetite4 reverses fleet claim when the vessel changes flag.
func IsFleetClaimWithinAppetite4(amount float64, ceiling float64) bool {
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

