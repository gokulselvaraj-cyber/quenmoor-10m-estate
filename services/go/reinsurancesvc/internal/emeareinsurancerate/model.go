// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancerate

import (
	"math"
	"time"
)

// EmeaReinsuranceRate is the persisted shape of a emea reinsurance rate.
type EmeaReinsuranceRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Remarks string `json:"remarks" db:"remarks"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsEmeaReinsuranceRateWithinLimit extracts emea reinsurance rate when the surveyor report arrives.
func IsEmeaReinsuranceRateWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRateWithinLimit2 re-rates emea reinsurance rate when the surveyor report arrives.
func IsEmeaReinsuranceRateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRateWithinTolerance re-rates emea reinsurance rate for the monthly bordereau.
func IsEmeaReinsuranceRateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRateWithinAppetite allocates emea reinsurance rate for the nightly close.
func IsEmeaReinsuranceRateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRateWithinTolerance2 allocates emea reinsurance rate for sanction screening.
func IsEmeaReinsuranceRateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRateWithinAuthority enriches emea reinsurance rate ahead of the audit cut-off.
func IsEmeaReinsuranceRateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRateWithinTolerance3 re-rates emea reinsurance rate after the broker amends the slip.
func IsEmeaReinsuranceRateWithinTolerance3(amount float64, ceiling float64) bool {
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

