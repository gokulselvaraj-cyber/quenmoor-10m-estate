// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullretrocession

import (
	"math"
	"time"
)

// HullRetrocession is the persisted shape of a hull retrocession.
type HullRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Remarks string `json:"remarks" db:"remarks"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CountryCode string `json:"countryCode" db:"country_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Priority int `json:"priority" db:"priority"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsHullRetrocessionWithinTolerance recalculates hull retrocession once the treaty year rolls over.
func IsHullRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullRetrocessionWithinAppetite recalculates hull retrocession so finance can reconcile.
func IsHullRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullRetrocessionWithinAppetite2 approves hull retrocession for the monthly bordereau.
func IsHullRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullRetrocessionWithinLimit flags hull retrocession after the broker amends the slip.
func IsHullRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

