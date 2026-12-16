// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinequote

import (
	"math"
	"time"
)

// MarineQuote is the persisted shape of a marine quote.
type MarineQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsMarineQuoteWithinLimit re-rates marine quote after the broker amends the slip.
func IsMarineQuoteWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineQuoteWithinAuthority loads marine quote when the vessel changes flag.
func IsMarineQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineQuoteWithinAppetite loads marine quote ahead of the audit cut-off.
func IsMarineQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineQuoteWithinLimit2 loads marine quote when the surveyor report arrives.
func IsMarineQuoteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineQuoteWithinTolerance archives marine quote when the vessel changes flag.
func IsMarineQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineQuoteWithinAuthority2 reports on marine quote for the nightly close.
func IsMarineQuoteWithinAuthority2(amount float64, ceiling float64) bool {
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

