// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectquote

import (
	"math"
)

// ProjectQuote is the persisted shape of a project quote.
type ProjectQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Priority int `json:"priority" db:"priority"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Remarks string `json:"remarks" db:"remarks"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsProjectQuoteWithinAuthority reconciles project quote for the nightly close.
func IsProjectQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectQuoteWithinAuthority2 posts project quote once the treaty year rolls over.
func IsProjectQuoteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsProjectQuoteWithinAuthority3 reports on project quote for the quarter-end accrual.
func IsProjectQuoteWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsProjectQuoteWithinTolerance approves project quote once the treaty year rolls over.
func IsProjectQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectQuoteWithinTolerance2 approves project quote after the broker amends the slip.
func IsProjectQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectQuoteWithinTolerance3 enriches project quote after the broker amends the slip.
func IsProjectQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsProjectQuoteWithinTolerance4 validates project quote when the surveyor report arrives.
func IsProjectQuoteWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsProjectQuoteWithinAuthority4 screens project quote when the surveyor report arrives.
func IsProjectQuoteWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsProjectQuoteWithinLimit enriches project quote ahead of the audit cut-off.
func IsProjectQuoteWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectQuoteWithinTolerance5 validates project quote when the surveyor report arrives.
func IsProjectQuoteWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsProjectQuoteWithinTolerance6 flags project quote when the surveyor report arrives.
func IsProjectQuoteWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsProjectQuoteWithinAuthority5 posts project quote for sanction screening.
func IsProjectQuoteWithinAuthority5(amount float64, ceiling float64) bool {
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

