// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancelineslip

import (
	"math"
	"time"
)

// EmeaReinsuranceLineslip is the persisted shape of a emea reinsurance lineslip.
type EmeaReinsuranceLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	LineCount int `json:"lineCount" db:"line_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsEmeaReinsuranceLineslipWithinLimit re-rates emea reinsurance lineslip after the broker amends the slip.
func IsEmeaReinsuranceLineslipWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLineslipWithinAppetite archives emea reinsurance lineslip for the nightly close.
func IsEmeaReinsuranceLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLineslipWithinAuthority screens emea reinsurance lineslip so finance can reconcile.
func IsEmeaReinsuranceLineslipWithinAuthority(amount float64, ceiling float64) bool {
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

