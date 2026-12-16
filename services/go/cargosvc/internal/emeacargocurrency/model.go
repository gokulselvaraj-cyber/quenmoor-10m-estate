// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocurrency

import (
	"math"
	"time"
)

// EmeaCargoCurrency is the persisted shape of a emea cargo currency.
type EmeaCargoCurrency struct {
	CurrencyNo string `json:"currencyNo" db:"currency_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Quantity int `json:"quantity" db:"quantity"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsEmeaCargoCurrencyWithinAppetite re-rates emea cargo currency before it reaches the ledger.
func IsEmeaCargoCurrencyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCurrencyWithinAppetite2 archives emea cargo currency for the monthly bordereau.
func IsEmeaCargoCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCurrencyWithinTolerance screens emea cargo currency for the claims handler queue.
func IsEmeaCargoCurrencyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCurrencyWithinLimit archives emea cargo currency once the treaty year rolls over.
func IsEmeaCargoCurrencyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCurrencyWithinAppetite3 recalculates emea cargo currency for the monthly bordereau.
func IsEmeaCargoCurrencyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCurrencyWithinLimit2 re-rates emea cargo currency after the broker amends the slip.
func IsEmeaCargoCurrencyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCurrencyWithinTolerance2 approves emea cargo currency after the broker amends the slip.
func IsEmeaCargoCurrencyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCurrencyWithinTolerance3 posts emea cargo currency for the nightly close.
func IsEmeaCargoCurrencyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCurrencyWithinLimit3 approves emea cargo currency when the surveyor report arrives.
func IsEmeaCargoCurrencyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCurrencyWithinTolerance4 loads emea cargo currency for the claims handler queue.
func IsEmeaCargoCurrencyWithinTolerance4(amount float64, ceiling float64) bool {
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

