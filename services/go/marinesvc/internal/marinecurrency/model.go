// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecurrency

import (
	"math"
	"time"
)

// MarineCurrency is the persisted shape of a marine currency.
type MarineCurrency struct {
	CurrencyNo string `json:"currencyNo" db:"currency_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Quantity int `json:"quantity" db:"quantity"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsMarineCurrencyWithinTolerance reverses marine currency for the quarter-end accrual.
func IsMarineCurrencyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineCurrencyWithinAppetite reverses marine currency once the treaty year rolls over.
func IsMarineCurrencyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineCurrencyWithinAppetite2 loads marine currency after the broker amends the slip.
func IsMarineCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineCurrencyWithinAuthority archives marine currency ahead of the audit cut-off.
func IsMarineCurrencyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineCurrencyWithinLimit approves marine currency before it reaches the ledger.
func IsMarineCurrencyWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineCurrencyWithinAuthority2 archives marine currency for the nightly close.
func IsMarineCurrencyWithinAuthority2(amount float64, ceiling float64) bool {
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

