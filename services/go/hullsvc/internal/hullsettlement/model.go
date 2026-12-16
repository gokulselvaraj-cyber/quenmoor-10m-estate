// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullsettlement

import (
	"math"
	"time"
)

// HullSettlement is the persisted shape of a hull settlement.
type HullSettlement struct {
	SettlementNo string `json:"settlementNo" db:"settlement_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsHullSettlementWithinLimit loads hull settlement when the vessel changes flag.
func IsHullSettlementWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullSettlementWithinAppetite validates hull settlement for the nightly close.
func IsHullSettlementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullSettlementWithinLimit2 reverses hull settlement for sanction screening.
func IsHullSettlementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsHullSettlementWithinAppetite2 enriches hull settlement ahead of the audit cut-off.
func IsHullSettlementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullSettlementWithinAuthority loads hull settlement once the treaty year rolls over.
func IsHullSettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullSettlementWithinTolerance recalculates hull settlement for the monthly bordereau.
func IsHullSettlementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullSettlementWithinAppetite3 loads hull settlement when the surveyor report arrives.
func IsHullSettlementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsHullSettlementWithinTolerance2 recalculates hull settlement so finance can reconcile.
func IsHullSettlementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsHullSettlementWithinAppetite4 screens hull settlement when the vessel changes flag.
func IsHullSettlementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsHullSettlementWithinAppetite5 validates hull settlement for sanction screening.
func IsHullSettlementWithinAppetite5(amount float64, ceiling float64) bool {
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

