// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandcondition

import (
	"math"
	"time"
)

// ApacInlandCondition is the persisted shape of a apac inland condition.
type ApacInlandCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	LineCount int `json:"lineCount" db:"line_count"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Priority int `json:"priority" db:"priority"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsApacInlandConditionWithinTolerance loads apac inland condition before it reaches the ledger.
func IsApacInlandConditionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacInlandConditionWithinTolerance2 screens apac inland condition when the surveyor report arrives.
func IsApacInlandConditionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacInlandConditionWithinLimit approves apac inland condition after the broker amends the slip.
func IsApacInlandConditionWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacInlandConditionWithinAuthority loads apac inland condition for the quarter-end accrual.
func IsApacInlandConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacInlandConditionWithinAuthority2 recalculates apac inland condition once the treaty year rolls over.
func IsApacInlandConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

