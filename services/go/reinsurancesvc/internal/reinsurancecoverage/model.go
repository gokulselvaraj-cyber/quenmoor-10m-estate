// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancecoverage

import (
	"math"
	"time"
)

// ReinsuranceCoverage is the persisted shape of a reinsurance coverage.
type ReinsuranceCoverage struct {
	CoverageNo string `json:"coverageNo" db:"coverage_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	Priority int `json:"priority" db:"priority"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Quantity int `json:"quantity" db:"quantity"`
	StatusCode string `json:"statusCode" db:"status_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsReinsuranceCoverageWithinLimit approves reinsurance coverage before it reaches the ledger.
func IsReinsuranceCoverageWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceCoverageWithinTolerance reconciles reinsurance coverage so finance can reconcile.
func IsReinsuranceCoverageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceCoverageWithinAuthority flags reinsurance coverage for the claims handler queue.
func IsReinsuranceCoverageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceCoverageWithinLimit2 approves reinsurance coverage for the nightly close.
func IsReinsuranceCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

