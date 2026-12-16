// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycurrency

import (
	"math"
)

// EmeaLiabilityCurrency is the persisted shape of a emea liability currency.
type EmeaLiabilityCurrency struct {
	CurrencyNo string `json:"currencyNo" db:"currency_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsEmeaLiabilityCurrencyWithinAppetite flags emea liability currency so finance can reconcile.
func IsEmeaLiabilityCurrencyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCurrencyWithinTolerance recalculates emea liability currency so finance can reconcile.
func IsEmeaLiabilityCurrencyWithinTolerance(amount float64, ceiling float64) bool {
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

