// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandquote

import (
	"math"
	"time"
)

// EmeaInlandQuote is the persisted shape of a emea inland quote.
type EmeaInlandQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	Priority int `json:"priority" db:"priority"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaInlandQuoteWithinLimit re-rates emea inland quote so finance can reconcile.
func IsEmeaInlandQuoteWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandQuoteWithinAuthority flags emea inland quote ahead of the audit cut-off.
func IsEmeaInlandQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandQuoteWithinAppetite reports on emea inland quote when the vessel changes flag.
func IsEmeaInlandQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandQuoteWithinTolerance allocates emea inland quote for the quarter-end accrual.
func IsEmeaInlandQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandQuoteWithinTolerance2 reverses emea inland quote for the claims handler queue.
func IsEmeaInlandQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandQuoteWithinTolerance3 reconciles emea inland quote once the treaty year rolls over.
func IsEmeaInlandQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandQuoteWithinTolerance4 screens emea inland quote before it reaches the ledger.
func IsEmeaInlandQuoteWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandQuoteWithinAppetite2 loads emea inland quote for the quarter-end accrual.
func IsEmeaInlandQuoteWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandQuoteWithinLimit2 re-rates emea inland quote for sanction screening.
func IsEmeaInlandQuoteWithinLimit2(amount float64, ceiling float64) bool {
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

