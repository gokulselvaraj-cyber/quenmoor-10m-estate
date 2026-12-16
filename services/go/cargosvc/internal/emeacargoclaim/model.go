// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoclaim

import (
	"math"
)

// EmeaCargoClaim is the persisted shape of a emea cargo claim.
type EmeaCargoClaim struct {
	ClaimNo string `json:"claimNo" db:"claim_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsEmeaCargoClaimWithinTolerance loads emea cargo claim after the broker amends the slip.
func IsEmeaCargoClaimWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoClaimWithinTolerance2 loads emea cargo claim once the treaty year rolls over.
func IsEmeaCargoClaimWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoClaimWithinLimit reverses emea cargo claim so finance can reconcile.
func IsEmeaCargoClaimWithinLimit(amount float64, ceiling float64) bool {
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

