// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorequote

import (
	"math"
	"time"
)

// EmeaOffshoreQuote is the persisted shape of a emea offshore quote.
type EmeaOffshoreQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Quantity int `json:"quantity" db:"quantity"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsEmeaOffshoreQuoteWithinAppetite reverses emea offshore quote for the nightly close.
func IsEmeaOffshoreQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreQuoteWithinTolerance posts emea offshore quote before it reaches the ledger.
func IsEmeaOffshoreQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreQuoteWithinTolerance2 reconciles emea offshore quote when the surveyor report arrives.
func IsEmeaOffshoreQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreQuoteWithinLimit posts emea offshore quote ahead of the audit cut-off.
func IsEmeaOffshoreQuoteWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreQuoteWithinTolerance3 re-rates emea offshore quote once the treaty year rolls over.
func IsEmeaOffshoreQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

