// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullcondition

import (
	"math"
	"time"
)

// ApacHullCondition is the persisted shape of a apac hull condition.
type ApacHullCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	LineCount int `json:"lineCount" db:"line_count"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Priority int `json:"priority" db:"priority"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsApacHullConditionWithinAppetite approves apac hull condition after the broker amends the slip.
func IsApacHullConditionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacHullConditionWithinAuthority flags apac hull condition ahead of the audit cut-off.
func IsApacHullConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacHullConditionWithinTolerance validates apac hull condition ahead of the audit cut-off.
func IsApacHullConditionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacHullConditionWithinAuthority2 screens apac hull condition for the claims handler queue.
func IsApacHullConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacHullConditionWithinAuthority3 flags apac hull condition after the broker amends the slip.
func IsApacHullConditionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacHullConditionWithinLimit archives apac hull condition for the nightly close.
func IsApacHullConditionWithinLimit(amount float64, ceiling float64) bool {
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

