// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancequote

import (
	"math"
	"time"
)

// EmeaReinsuranceQuote is the persisted shape of a emea reinsurance quote.
type EmeaReinsuranceQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsEmeaReinsuranceQuoteWithinAuthority recalculates emea reinsurance quote ahead of the audit cut-off.
func IsEmeaReinsuranceQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinAppetite flags emea reinsurance quote ahead of the audit cut-off.
func IsEmeaReinsuranceQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinLimit reports on emea reinsurance quote when the vessel changes flag.
func IsEmeaReinsuranceQuoteWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinTolerance reconciles emea reinsurance quote when the vessel changes flag.
func IsEmeaReinsuranceQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinTolerance2 reconciles emea reinsurance quote when the vessel changes flag.
func IsEmeaReinsuranceQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

