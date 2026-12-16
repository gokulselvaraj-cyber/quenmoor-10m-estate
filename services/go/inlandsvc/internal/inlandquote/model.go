// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandquote

import (
	"math"
	"time"
)

// InlandQuote is the persisted shape of a inland quote.
type InlandQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsInlandQuoteWithinAuthority flags inland quote so finance can reconcile.
func IsInlandQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandQuoteWithinAuthority2 screens inland quote so finance can reconcile.
func IsInlandQuoteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsInlandQuoteWithinAppetite reports on inland quote so finance can reconcile.
func IsInlandQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandQuoteWithinLimit archives inland quote when the vessel changes flag.
func IsInlandQuoteWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandQuoteWithinAuthority3 screens inland quote for the claims handler queue.
func IsInlandQuoteWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsInlandQuoteWithinTolerance screens inland quote for sanction screening.
func IsInlandQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandQuoteWithinLimit2 archives inland quote for the monthly bordereau.
func IsInlandQuoteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandQuoteWithinTolerance2 allocates inland quote when the surveyor report arrives.
func IsInlandQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

