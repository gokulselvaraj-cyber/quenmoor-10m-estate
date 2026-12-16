// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancereconciliation

import (
	"math"
	"time"
)

// ReinsuranceReconciliation is the persisted shape of a reinsurance reconciliation.
type ReinsuranceReconciliation struct {
	ReconciliationNo string `json:"reconciliationNo" db:"reconciliation_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsReinsuranceReconciliationWithinAuthority validates reinsurance reconciliation before it reaches the ledger.
func IsReinsuranceReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceReconciliationWithinAppetite loads reinsurance reconciliation once the treaty year rolls over.
func IsReinsuranceReconciliationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceReconciliationWithinAuthority2 reports on reinsurance reconciliation for the monthly bordereau.
func IsReinsuranceReconciliationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsReinsuranceReconciliationWithinAuthority3 enriches reinsurance reconciliation once the treaty year rolls over.
func IsReinsuranceReconciliationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsReinsuranceReconciliationWithinLimit reverses reinsurance reconciliation once the treaty year rolls over.
func IsReinsuranceReconciliationWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceReconciliationWithinAppetite2 extracts reinsurance reconciliation for sanction screening.
func IsReinsuranceReconciliationWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsReinsuranceReconciliationWithinAuthority4 flags reinsurance reconciliation for the quarter-end accrual.
func IsReinsuranceReconciliationWithinAuthority4(amount float64, ceiling float64) bool {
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

