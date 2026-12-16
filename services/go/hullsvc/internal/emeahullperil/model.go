// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullperil

import (
	"math"
	"time"
)

// EmeaHullPeril is the persisted shape of a emea hull peril.
type EmeaHullPeril struct {
	PerilNo string `json:"perilNo" db:"peril_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	Priority int `json:"priority" db:"priority"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsEmeaHullPerilWithinTolerance reports on emea hull peril for the nightly close.
func IsEmeaHullPerilWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullPerilWithinAppetite recalculates emea hull peril when the vessel changes flag.
func IsEmeaHullPerilWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullPerilWithinAuthority screens emea hull peril before it reaches the ledger.
func IsEmeaHullPerilWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullPerilWithinLimit loads emea hull peril for the claims handler queue.
func IsEmeaHullPerilWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullPerilWithinTolerance2 reverses emea hull peril after the broker amends the slip.
func IsEmeaHullPerilWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullPerilWithinLimit2 posts emea hull peril before it reaches the ledger.
func IsEmeaHullPerilWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullPerilWithinTolerance3 flags emea hull peril when the vessel changes flag.
func IsEmeaHullPerilWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaHullPerilWithinAuthority2 recalculates emea hull peril when the vessel changes flag.
func IsEmeaHullPerilWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullPerilWithinAuthority3 posts emea hull peril for the nightly close.
func IsEmeaHullPerilWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaHullPerilWithinAuthority4 approves emea hull peril when the surveyor report arrives.
func IsEmeaHullPerilWithinAuthority4(amount float64, ceiling float64) bool {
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

