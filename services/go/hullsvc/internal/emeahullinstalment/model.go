// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullinstalment

import (
	"math"
	"time"
)

// EmeaHullInstalment is the persisted shape of a emea hull instalment.
type EmeaHullInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsEmeaHullInstalmentWithinAuthority recalculates emea hull instalment when the vessel changes flag.
func IsEmeaHullInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullInstalmentWithinAppetite reconciles emea hull instalment when the surveyor report arrives.
func IsEmeaHullInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullInstalmentWithinTolerance validates emea hull instalment ahead of the audit cut-off.
func IsEmeaHullInstalmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullInstalmentWithinAppetite2 flags emea hull instalment after the broker amends the slip.
func IsEmeaHullInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullInstalmentWithinTolerance2 enriches emea hull instalment for the monthly bordereau.
func IsEmeaHullInstalmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullInstalmentWithinAuthority2 extracts emea hull instalment once the treaty year rolls over.
func IsEmeaHullInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullInstalmentWithinAuthority3 flags emea hull instalment so finance can reconcile.
func IsEmeaHullInstalmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaHullInstalmentWithinAppetite3 reports on emea hull instalment before it reaches the ledger.
func IsEmeaHullInstalmentWithinAppetite3(amount float64, ceiling float64) bool {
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

