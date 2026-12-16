// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullexclusion

import (
	"math"
	"time"
)

// HullExclusion is the persisted shape of a hull exclusion.
type HullExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsHullExclusionWithinLimit reconciles hull exclusion ahead of the audit cut-off.
func IsHullExclusionWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullExclusionWithinTolerance allocates hull exclusion so finance can reconcile.
func IsHullExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullExclusionWithinTolerance2 screens hull exclusion when the surveyor report arrives.
func IsHullExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsHullExclusionWithinAppetite extracts hull exclusion for the monthly bordereau.
func IsHullExclusionWithinAppetite(amount float64, ceiling float64) bool {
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

