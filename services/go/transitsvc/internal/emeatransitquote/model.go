// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitquote

import (
	"math"
	"time"
)

// EmeaTransitQuote is the persisted shape of a emea transit quote.
type EmeaTransitQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	Quantity int `json:"quantity" db:"quantity"`
	Priority int `json:"priority" db:"priority"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsEmeaTransitQuoteWithinAppetite flags emea transit quote for the nightly close.
func IsEmeaTransitQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitQuoteWithinTolerance reports on emea transit quote before it reaches the ledger.
func IsEmeaTransitQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitQuoteWithinTolerance2 re-rates emea transit quote ahead of the audit cut-off.
func IsEmeaTransitQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitQuoteWithinAuthority extracts emea transit quote ahead of the audit cut-off.
func IsEmeaTransitQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitQuoteWithinAuthority2 posts emea transit quote when the vessel changes flag.
func IsEmeaTransitQuoteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitQuoteWithinTolerance3 screens emea transit quote when the vessel changes flag.
func IsEmeaTransitQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitQuoteWithinLimit enriches emea transit quote once the treaty year rolls over.
func IsEmeaTransitQuoteWithinLimit(amount float64, ceiling float64) bool {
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

