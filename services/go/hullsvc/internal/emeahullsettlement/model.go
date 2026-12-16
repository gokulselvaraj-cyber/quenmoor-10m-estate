// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullsettlement

import (
	"math"
	"time"
)

// EmeaHullSettlement is the persisted shape of a emea hull settlement.
type EmeaHullSettlement struct {
	SettlementNo string `json:"settlementNo" db:"settlement_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Priority int `json:"priority" db:"priority"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaHullSettlementWithinAuthority reverses emea hull settlement for the monthly bordereau.
func IsEmeaHullSettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullSettlementWithinAuthority2 allocates emea hull settlement when the surveyor report arrives.
func IsEmeaHullSettlementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullSettlementWithinLimit validates emea hull settlement for sanction screening.
func IsEmeaHullSettlementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullSettlementWithinLimit2 enriches emea hull settlement for the monthly bordereau.
func IsEmeaHullSettlementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullSettlementWithinAuthority3 loads emea hull settlement before it reaches the ledger.
func IsEmeaHullSettlementWithinAuthority3(amount float64, ceiling float64) bool {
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

