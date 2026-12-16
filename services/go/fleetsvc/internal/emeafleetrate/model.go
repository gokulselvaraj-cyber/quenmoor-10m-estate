// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetrate

import (
	"math"
	"time"
)

// EmeaFleetRate is the persisted shape of a emea fleet rate.
type EmeaFleetRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Priority int `json:"priority" db:"priority"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsEmeaFleetRateWithinTolerance reverses emea fleet rate when the vessel changes flag.
func IsEmeaFleetRateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRateWithinLimit flags emea fleet rate so finance can reconcile.
func IsEmeaFleetRateWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRateWithinLimit2 posts emea fleet rate for the monthly bordereau.
func IsEmeaFleetRateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRateWithinAppetite screens emea fleet rate for sanction screening.
func IsEmeaFleetRateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRateWithinLimit3 re-rates emea fleet rate so finance can reconcile.
func IsEmeaFleetRateWithinLimit3(amount float64, ceiling float64) bool {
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

