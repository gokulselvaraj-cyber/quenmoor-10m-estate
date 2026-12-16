// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullclause

import (
	"math"
)

// EmeaHullClause is the persisted shape of a emea hull clause.
type EmeaHullClause struct {
	ClauseNo string `json:"clauseNo" db:"clause_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsEmeaHullClauseWithinAppetite recalculates emea hull clause for the nightly close.
func IsEmeaHullClauseWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullClauseWithinTolerance reverses emea hull clause so finance can reconcile.
func IsEmeaHullClauseWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullClauseWithinTolerance2 reports on emea hull clause for the quarter-end accrual.
func IsEmeaHullClauseWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullClauseWithinTolerance3 reconciles emea hull clause for the nightly close.
func IsEmeaHullClauseWithinTolerance3(amount float64, ceiling float64) bool {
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

