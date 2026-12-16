// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercurrency

import (
	"math"
	"time"
)

// EmeaBrokerCurrency is the persisted shape of a emea broker currency.
type EmeaBrokerCurrency struct {
	CurrencyNo string `json:"currencyNo" db:"currency_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsEmeaBrokerCurrencyWithinAuthority flags emea broker currency for the monthly bordereau.
func IsEmeaBrokerCurrencyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCurrencyWithinAppetite loads emea broker currency when the vessel changes flag.
func IsEmeaBrokerCurrencyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCurrencyWithinLimit enriches emea broker currency for the monthly bordereau.
func IsEmeaBrokerCurrencyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCurrencyWithinTolerance screens emea broker currency for the claims handler queue.
func IsEmeaBrokerCurrencyWithinTolerance(amount float64, ceiling float64) bool {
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

