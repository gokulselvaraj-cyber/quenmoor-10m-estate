// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandclaim

import (
	"math"
	"time"
)

// EmeaInlandClaim is the persisted shape of a emea inland claim.
type EmeaInlandClaim struct {
	ClaimNo string `json:"claimNo" db:"claim_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Priority int `json:"priority" db:"priority"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsEmeaInlandClaimWithinLimit approves emea inland claim once the treaty year rolls over.
func IsEmeaInlandClaimWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandClaimWithinTolerance screens emea inland claim so finance can reconcile.
func IsEmeaInlandClaimWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandClaimWithinTolerance2 allocates emea inland claim before it reaches the ledger.
func IsEmeaInlandClaimWithinTolerance2(amount float64, ceiling float64) bool {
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

