// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerquote

import (
	"math"
	"time"
)

// EmeaBrokerQuote is the persisted shape of a emea broker quote.
type EmeaBrokerQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsEmeaBrokerQuoteWithinAppetite archives emea broker quote ahead of the audit cut-off.
func IsEmeaBrokerQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerQuoteWithinAuthority posts emea broker quote for the claims handler queue.
func IsEmeaBrokerQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerQuoteWithinTolerance approves emea broker quote when the vessel changes flag.
func IsEmeaBrokerQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerQuoteWithinAppetite2 reconciles emea broker quote before it reaches the ledger.
func IsEmeaBrokerQuoteWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerQuoteWithinAppetite3 flags emea broker quote so finance can reconcile.
func IsEmeaBrokerQuoteWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerQuoteWithinAppetite4 approves emea broker quote so finance can reconcile.
func IsEmeaBrokerQuoteWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerQuoteWithinTolerance2 allocates emea broker quote for the quarter-end accrual.
func IsEmeaBrokerQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerQuoteWithinAuthority2 allocates emea broker quote when the surveyor report arrives.
func IsEmeaBrokerQuoteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerQuoteWithinAuthority3 reverses emea broker quote for the monthly bordereau.
func IsEmeaBrokerQuoteWithinAuthority3(amount float64, ceiling float64) bool {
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

