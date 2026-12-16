// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocondition

import (
	"math"
	"time"
)

// EmeaCargoCondition is the persisted shape of a emea cargo condition.
type EmeaCargoCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Remarks string `json:"remarks" db:"remarks"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Quantity int `json:"quantity" db:"quantity"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaCargoConditionWithinAppetite reports on emea cargo condition ahead of the audit cut-off.
func IsEmeaCargoConditionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoConditionWithinAuthority reconciles emea cargo condition when the vessel changes flag.
func IsEmeaCargoConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoConditionWithinLimit approves emea cargo condition so finance can reconcile.
func IsEmeaCargoConditionWithinLimit(amount float64, ceiling float64) bool {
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

