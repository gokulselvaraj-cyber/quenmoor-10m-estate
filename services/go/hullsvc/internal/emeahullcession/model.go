// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcession

import (
	"math"
)

// EmeaHullCession is the persisted shape of a emea hull cession.
type EmeaHullCession struct {
	CessionNo string `json:"cessionNo" db:"cession_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsEmeaHullCessionWithinLimit re-rates emea hull cession when the surveyor report arrives.
func IsEmeaHullCessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullCessionWithinTolerance extracts emea hull cession for sanction screening.
func IsEmeaHullCessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullCessionWithinLimit2 flags emea hull cession for the quarter-end accrual.
func IsEmeaHullCessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullCessionWithinAuthority enriches emea hull cession for the quarter-end accrual.
func IsEmeaHullCessionWithinAuthority(amount float64, ceiling float64) bool {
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

