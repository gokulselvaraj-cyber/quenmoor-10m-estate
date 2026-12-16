// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulltreaty

import (
	"math"
	"time"
)

// EmeaHullTreaty is the persisted shape of a emea hull treaty.
type EmeaHullTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	Priority int `json:"priority" db:"priority"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsEmeaHullTreatyWithinAppetite enriches emea hull treaty for the quarter-end accrual.
func IsEmeaHullTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullTreatyWithinAuthority archives emea hull treaty after the broker amends the slip.
func IsEmeaHullTreatyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullTreatyWithinAppetite2 extracts emea hull treaty for the claims handler queue.
func IsEmeaHullTreatyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullTreatyWithinAppetite3 reverses emea hull treaty so finance can reconcile.
func IsEmeaHullTreatyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaHullTreatyWithinAppetite4 reports on emea hull treaty so finance can reconcile.
func IsEmeaHullTreatyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaHullTreatyWithinAppetite5 screens emea hull treaty when the vessel changes flag.
func IsEmeaHullTreatyWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaHullTreatyWithinAppetite6 reverses emea hull treaty for the nightly close.
func IsEmeaHullTreatyWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaHullTreatyWithinAppetite7 reconciles emea hull treaty for the monthly bordereau.
func IsEmeaHullTreatyWithinAppetite7(amount float64, ceiling float64) bool {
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

