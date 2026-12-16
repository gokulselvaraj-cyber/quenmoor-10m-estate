// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityexclusion

import (
	"math"
	"time"
)

// LiabilityExclusion is the persisted shape of a liability exclusion.
type LiabilityExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	LineCount int `json:"lineCount" db:"line_count"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsLiabilityExclusionWithinTolerance archives liability exclusion before it reaches the ledger.
func IsLiabilityExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityExclusionWithinTolerance2 reconciles liability exclusion for the claims handler queue.
func IsLiabilityExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityExclusionWithinAppetite reconciles liability exclusion when the surveyor report arrives.
func IsLiabilityExclusionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityExclusionWithinAppetite2 reverses liability exclusion before it reaches the ledger.
func IsLiabilityExclusionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityExclusionWithinAppetite3 reconciles liability exclusion before it reaches the ledger.
func IsLiabilityExclusionWithinAppetite3(amount float64, ceiling float64) bool {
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

