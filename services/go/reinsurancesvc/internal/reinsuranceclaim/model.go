// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceclaim

import (
	"math"
	"time"
)

// ReinsuranceClaim is the persisted shape of a reinsurance claim.
type ReinsuranceClaim struct {
	ClaimNo string `json:"claimNo" db:"claim_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsReinsuranceClaimWithinTolerance recalculates reinsurance claim for the nightly close.
func IsReinsuranceClaimWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceClaimWithinAuthority reports on reinsurance claim so finance can reconcile.
func IsReinsuranceClaimWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceClaimWithinTolerance2 reconciles reinsurance claim for the nightly close.
func IsReinsuranceClaimWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsReinsuranceClaimWithinAppetite reverses reinsurance claim ahead of the audit cut-off.
func IsReinsuranceClaimWithinAppetite(amount float64, ceiling float64) bool {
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

