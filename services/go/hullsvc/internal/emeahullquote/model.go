// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullquote

import (
	"math"
	"time"
)

// EmeaHullQuote is the persisted shape of a emea hull quote.
type EmeaHullQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Priority int `json:"priority" db:"priority"`
	Remarks string `json:"remarks" db:"remarks"`
	Quantity int `json:"quantity" db:"quantity"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaHullQuoteWithinAuthority enriches emea hull quote for the claims handler queue.
func IsEmeaHullQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullQuoteWithinAppetite validates emea hull quote so finance can reconcile.
func IsEmeaHullQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullQuoteWithinAuthority2 loads emea hull quote after the broker amends the slip.
func IsEmeaHullQuoteWithinAuthority2(amount float64, ceiling float64) bool {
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

