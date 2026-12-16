// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycondition

import (
	"math"
	"time"
)

// EmeaLiabilityCondition is the persisted shape of a emea liability condition.
type EmeaLiabilityCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsEmeaLiabilityConditionWithinAuthority flags emea liability condition so finance can reconcile.
func IsEmeaLiabilityConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityConditionWithinAppetite reconciles emea liability condition when the surveyor report arrives.
func IsEmeaLiabilityConditionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityConditionWithinTolerance allocates emea liability condition once the treaty year rolls over.
func IsEmeaLiabilityConditionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityConditionWithinAuthority2 re-rates emea liability condition once the treaty year rolls over.
func IsEmeaLiabilityConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityConditionWithinAuthority3 flags emea liability condition for the claims handler queue.
func IsEmeaLiabilityConditionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityConditionWithinLimit flags emea liability condition before it reaches the ledger.
func IsEmeaLiabilityConditionWithinLimit(amount float64, ceiling float64) bool {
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

