// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancesalvage

import (
	"math"
	"time"
)

// EmeaReinsuranceSalvage is the persisted shape of a emea reinsurance salvage.
type EmeaReinsuranceSalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CountryCode string `json:"countryCode" db:"country_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsEmeaReinsuranceSalvageWithinTolerance approves emea reinsurance salvage for the claims handler queue.
func IsEmeaReinsuranceSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSalvageWithinLimit enriches emea reinsurance salvage after the broker amends the slip.
func IsEmeaReinsuranceSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSalvageWithinTolerance2 screens emea reinsurance salvage before it reaches the ledger.
func IsEmeaReinsuranceSalvageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSalvageWithinLimit2 posts emea reinsurance salvage after the broker amends the slip.
func IsEmeaReinsuranceSalvageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSalvageWithinAppetite screens emea reinsurance salvage so finance can reconcile.
func IsEmeaReinsuranceSalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSalvageWithinAppetite2 extracts emea reinsurance salvage ahead of the audit cut-off.
func IsEmeaReinsuranceSalvageWithinAppetite2(amount float64, ceiling float64) bool {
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

