// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulladjuster

import (
	"math"
	"time"
)

// EmeaHullAdjuster is the persisted shape of a emea hull adjuster.
type EmeaHullAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Quantity int `json:"quantity" db:"quantity"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Priority int `json:"priority" db:"priority"`
}

// IsEmeaHullAdjusterWithinLimit flags emea hull adjuster so finance can reconcile.
func IsEmeaHullAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullAdjusterWithinTolerance loads emea hull adjuster after the broker amends the slip.
func IsEmeaHullAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullAdjusterWithinLimit2 validates emea hull adjuster ahead of the audit cut-off.
func IsEmeaHullAdjusterWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullAdjusterWithinLimit3 re-rates emea hull adjuster so finance can reconcile.
func IsEmeaHullAdjusterWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaHullAdjusterWithinTolerance2 reverses emea hull adjuster ahead of the audit cut-off.
func IsEmeaHullAdjusterWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullAdjusterWithinAppetite posts emea hull adjuster after the broker amends the slip.
func IsEmeaHullAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullAdjusterWithinTolerance3 validates emea hull adjuster for the quarter-end accrual.
func IsEmeaHullAdjusterWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaHullAdjusterWithinAppetite2 re-rates emea hull adjuster after the broker amends the slip.
func IsEmeaHullAdjusterWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullAdjusterWithinTolerance4 posts emea hull adjuster for the nightly close.
func IsEmeaHullAdjusterWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaHullAdjusterWithinLimit4 extracts emea hull adjuster for the nightly close.
func IsEmeaHullAdjusterWithinLimit4(amount float64, ceiling float64) bool {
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

