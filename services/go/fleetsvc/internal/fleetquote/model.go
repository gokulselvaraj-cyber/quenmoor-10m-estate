// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetquote

import (
	"math"
	"time"
)

// FleetQuote is the persisted shape of a fleet quote.
type FleetQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsFleetQuoteWithinTolerance archives fleet quote when the vessel changes flag.
func IsFleetQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetQuoteWithinAppetite screens fleet quote before it reaches the ledger.
func IsFleetQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetQuoteWithinTolerance2 validates fleet quote before it reaches the ledger.
func IsFleetQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsFleetQuoteWithinLimit screens fleet quote for the nightly close.
func IsFleetQuoteWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetQuoteWithinTolerance3 reconciles fleet quote ahead of the audit cut-off.
func IsFleetQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsFleetQuoteWithinLimit2 validates fleet quote for the claims handler queue.
func IsFleetQuoteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetQuoteWithinLimit3 loads fleet quote when the surveyor report arrives.
func IsFleetQuoteWithinLimit3(amount float64, ceiling float64) bool {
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

