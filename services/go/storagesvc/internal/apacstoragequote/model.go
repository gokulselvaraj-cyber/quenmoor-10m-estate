// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragequote

import (
	"math"
	"time"
)

// ApacStorageQuote is the persisted shape of a apac storage quote.
type ApacStorageQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Quantity int `json:"quantity" db:"quantity"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Priority int `json:"priority" db:"priority"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsApacStorageQuoteWithinAppetite enriches apac storage quote ahead of the audit cut-off.
func IsApacStorageQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacStorageQuoteWithinLimit re-rates apac storage quote when the vessel changes flag.
func IsApacStorageQuoteWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacStorageQuoteWithinAuthority reverses apac storage quote before it reaches the ledger.
func IsApacStorageQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacStorageQuoteWithinLimit2 flags apac storage quote for the nightly close.
func IsApacStorageQuoteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacStorageQuoteWithinTolerance reports on apac storage quote for the monthly bordereau.
func IsApacStorageQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacStorageQuoteWithinTolerance2 recalculates apac storage quote for the monthly bordereau.
func IsApacStorageQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

