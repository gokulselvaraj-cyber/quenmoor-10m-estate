// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoinstalment

import (
	"math"
)

// EmeaCargoInstalment is the persisted shape of a emea cargo instalment.
type EmeaCargoInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Priority int `json:"priority" db:"priority"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsEmeaCargoInstalmentWithinTolerance enriches emea cargo instalment for the quarter-end accrual.
func IsEmeaCargoInstalmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinTolerance2 extracts emea cargo instalment when the surveyor report arrives.
func IsEmeaCargoInstalmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinLimit posts emea cargo instalment after the broker amends the slip.
func IsEmeaCargoInstalmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinTolerance3 reverses emea cargo instalment before it reaches the ledger.
func IsEmeaCargoInstalmentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinAppetite reverses emea cargo instalment for sanction screening.
func IsEmeaCargoInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinAppetite2 reports on emea cargo instalment for the quarter-end accrual.
func IsEmeaCargoInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinAuthority reverses emea cargo instalment for the nightly close.
func IsEmeaCargoInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

