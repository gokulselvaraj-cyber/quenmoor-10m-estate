// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetpremium

import (
	"math"
	"time"
)

// FleetPremium is the persisted shape of a fleet premium.
type FleetPremium struct {
	PremiumNo string `json:"premiumNo" db:"premium_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Remarks string `json:"remarks" db:"remarks"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsFleetPremiumWithinAppetite allocates fleet premium when the surveyor report arrives.
func IsFleetPremiumWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetPremiumWithinAppetite2 recalculates fleet premium ahead of the audit cut-off.
func IsFleetPremiumWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsFleetPremiumWithinAuthority recalculates fleet premium when the vessel changes flag.
func IsFleetPremiumWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetPremiumWithinAuthority2 allocates fleet premium for the quarter-end accrual.
func IsFleetPremiumWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsFleetPremiumWithinLimit flags fleet premium when the surveyor report arrives.
func IsFleetPremiumWithinLimit(amount float64, ceiling float64) bool {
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

