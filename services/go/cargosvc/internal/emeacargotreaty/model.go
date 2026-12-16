// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargotreaty

import (
	"math"
	"time"
)

// EmeaCargoTreaty is the persisted shape of a emea cargo treaty.
type EmeaCargoTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsEmeaCargoTreatyWithinTolerance screens emea cargo treaty ahead of the audit cut-off.
func IsEmeaCargoTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoTreatyWithinLimit reverses emea cargo treaty after the broker amends the slip.
func IsEmeaCargoTreatyWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaCargoTreatyWithinTolerance2 allocates emea cargo treaty so finance can reconcile.
func IsEmeaCargoTreatyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoTreatyWithinAuthority screens emea cargo treaty for the quarter-end accrual.
func IsEmeaCargoTreatyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoTreatyWithinTolerance3 loads emea cargo treaty so finance can reconcile.
func IsEmeaCargoTreatyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoTreatyWithinAuthority2 screens emea cargo treaty so finance can reconcile.
func IsEmeaCargoTreatyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoTreatyWithinTolerance4 reports on emea cargo treaty after the broker amends the slip.
func IsEmeaCargoTreatyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoTreatyWithinAppetite enriches emea cargo treaty for the claims handler queue.
func IsEmeaCargoTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

