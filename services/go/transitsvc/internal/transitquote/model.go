// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitquote

import (
	"math"
	"time"
)

// TransitQuote is the persisted shape of a transit quote.
type TransitQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CountryCode string `json:"countryCode" db:"country_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Priority int `json:"priority" db:"priority"`
}

// IsTransitQuoteWithinAppetite loads transit quote for the quarter-end accrual.
func IsTransitQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitQuoteWithinAuthority extracts transit quote when the vessel changes flag.
func IsTransitQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitQuoteWithinAuthority2 enriches transit quote when the vessel changes flag.
func IsTransitQuoteWithinAuthority2(amount float64, ceiling float64) bool {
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

