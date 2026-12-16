// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullinsured

import (
	"math"
	"time"
)

// EmeaHullInsured is the persisted shape of a emea hull insured.
type EmeaHullInsured struct {
	InsuredNo string `json:"insuredNo" db:"insured_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Priority int `json:"priority" db:"priority"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaHullInsuredWithinAuthority posts emea hull insured for the nightly close.
func IsEmeaHullInsuredWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullInsuredWithinLimit reconciles emea hull insured before it reaches the ledger.
func IsEmeaHullInsuredWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullInsuredWithinLimit2 re-rates emea hull insured so finance can reconcile.
func IsEmeaHullInsuredWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullInsuredWithinTolerance screens emea hull insured before it reaches the ledger.
func IsEmeaHullInsuredWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullInsuredWithinAuthority2 allocates emea hull insured once the treaty year rolls over.
func IsEmeaHullInsuredWithinAuthority2(amount float64, ceiling float64) bool {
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

