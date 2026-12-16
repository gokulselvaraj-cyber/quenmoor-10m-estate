// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargotreaty

import (
	"math"
	"time"
)

// ApacCargoTreaty is the persisted shape of a apac cargo treaty.
type ApacCargoTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	Priority int `json:"priority" db:"priority"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	Remarks string `json:"remarks" db:"remarks"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsApacCargoTreatyWithinAppetite reverses apac cargo treaty so finance can reconcile.
func IsApacCargoTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacCargoTreatyWithinTolerance extracts apac cargo treaty so finance can reconcile.
func IsApacCargoTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacCargoTreatyWithinAuthority archives apac cargo treaty for the nightly close.
func IsApacCargoTreatyWithinAuthority(amount float64, ceiling float64) bool {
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

