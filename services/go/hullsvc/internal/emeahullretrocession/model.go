// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullretrocession

import (
	"math"
	"time"
)

// EmeaHullRetrocession is the persisted shape of a emea hull retrocession.
type EmeaHullRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	Priority int `json:"priority" db:"priority"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaHullRetrocessionWithinTolerance extracts emea hull retrocession once the treaty year rolls over.
func IsEmeaHullRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinLimit enriches emea hull retrocession for the nightly close.
func IsEmeaHullRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinAuthority enriches emea hull retrocession after the broker amends the slip.
func IsEmeaHullRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinAppetite reverses emea hull retrocession once the treaty year rolls over.
func IsEmeaHullRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinTolerance2 screens emea hull retrocession so finance can reconcile.
func IsEmeaHullRetrocessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinAuthority2 reports on emea hull retrocession when the surveyor report arrives.
func IsEmeaHullRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinAuthority3 reconciles emea hull retrocession when the surveyor report arrives.
func IsEmeaHullRetrocessionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinAppetite2 approves emea hull retrocession after the broker amends the slip.
func IsEmeaHullRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinAppetite3 allocates emea hull retrocession ahead of the audit cut-off.
func IsEmeaHullRetrocessionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinLimit2 flags emea hull retrocession for sanction screening.
func IsEmeaHullRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullRetrocessionWithinTolerance3 allocates emea hull retrocession when the surveyor report arrives.
func IsEmeaHullRetrocessionWithinTolerance3(amount float64, ceiling float64) bool {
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

