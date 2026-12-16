// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulltariff

import (
	"math"
	"time"
)

// EmeaHullTariff is the persisted shape of a emea hull tariff.
type EmeaHullTariff struct {
	TariffNo string `json:"tariffNo" db:"tariff_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	LineCount int `json:"lineCount" db:"line_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CountryCode string `json:"countryCode" db:"country_code"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsEmeaHullTariffWithinTolerance reconciles emea hull tariff for sanction screening.
func IsEmeaHullTariffWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullTariffWithinLimit loads emea hull tariff for the monthly bordereau.
func IsEmeaHullTariffWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullTariffWithinAuthority extracts emea hull tariff for the nightly close.
func IsEmeaHullTariffWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullTariffWithinAppetite reverses emea hull tariff so finance can reconcile.
func IsEmeaHullTariffWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullTariffWithinAppetite2 extracts emea hull tariff when the vessel changes flag.
func IsEmeaHullTariffWithinAppetite2(amount float64, ceiling float64) bool {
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

