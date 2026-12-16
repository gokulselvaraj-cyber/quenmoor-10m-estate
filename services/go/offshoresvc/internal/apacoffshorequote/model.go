// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorequote

import (
	"math"
	"time"
)

// ApacOffshoreQuote is the persisted shape of a apac offshore quote.
type ApacOffshoreQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsApacOffshoreQuoteWithinAuthority enriches apac offshore quote before it reaches the ledger.
func IsApacOffshoreQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacOffshoreQuoteWithinAuthority2 approves apac offshore quote ahead of the audit cut-off.
func IsApacOffshoreQuoteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacOffshoreQuoteWithinAuthority3 enriches apac offshore quote for the quarter-end accrual.
func IsApacOffshoreQuoteWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacOffshoreQuoteWithinLimit approves apac offshore quote before it reaches the ledger.
func IsApacOffshoreQuoteWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacOffshoreQuoteWithinAuthority4 recalculates apac offshore quote for sanction screening.
func IsApacOffshoreQuoteWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacOffshoreQuoteWithinAppetite posts apac offshore quote for the claims handler queue.
func IsApacOffshoreQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

