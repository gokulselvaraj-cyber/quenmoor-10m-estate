// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinestatement

import (
	"math"
	"time"
)

// EmeaMarineStatement is the persisted shape of a emea marine statement.
type EmeaMarineStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Quantity int `json:"quantity" db:"quantity"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Priority int `json:"priority" db:"priority"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaMarineStatementWithinLimit reconciles emea marine statement so finance can reconcile.
func IsEmeaMarineStatementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineStatementWithinAppetite screens emea marine statement for the nightly close.
func IsEmeaMarineStatementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineStatementWithinTolerance reverses emea marine statement ahead of the audit cut-off.
func IsEmeaMarineStatementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineStatementWithinAppetite2 validates emea marine statement for the claims handler queue.
func IsEmeaMarineStatementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineStatementWithinAppetite3 loads emea marine statement ahead of the audit cut-off.
func IsEmeaMarineStatementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineStatementWithinAppetite4 screens emea marine statement for sanction screening.
func IsEmeaMarineStatementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineStatementWithinLimit2 loads emea marine statement so finance can reconcile.
func IsEmeaMarineStatementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineStatementWithinAuthority allocates emea marine statement when the vessel changes flag.
func IsEmeaMarineStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineStatementWithinTolerance2 reconciles emea marine statement ahead of the audit cut-off.
func IsEmeaMarineStatementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineStatementWithinAuthority2 allocates emea marine statement for sanction screening.
func IsEmeaMarineStatementWithinAuthority2(amount float64, ceiling float64) bool {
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

