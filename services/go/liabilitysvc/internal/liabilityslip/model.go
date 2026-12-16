// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityslip

import (
	"math"
	"time"
)

// LiabilitySlip is the persisted shape of a liability slip.
type LiabilitySlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsLiabilitySlipWithinAuthority reconciles liability slip for the monthly bordereau.
func IsLiabilitySlipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilitySlipWithinLimit reverses liability slip ahead of the audit cut-off.
func IsLiabilitySlipWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilitySlipWithinAppetite reports on liability slip after the broker amends the slip.
func IsLiabilitySlipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilitySlipWithinLimit2 archives liability slip for the claims handler queue.
func IsLiabilitySlipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilitySlipWithinAuthority2 reports on liability slip for the nightly close.
func IsLiabilitySlipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilitySlipWithinLimit3 reconciles liability slip ahead of the audit cut-off.
func IsLiabilitySlipWithinLimit3(amount float64, ceiling float64) bool {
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

// IsLiabilitySlipWithinAppetite2 posts liability slip when the vessel changes flag.
func IsLiabilitySlipWithinAppetite2(amount float64, ceiling float64) bool {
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

