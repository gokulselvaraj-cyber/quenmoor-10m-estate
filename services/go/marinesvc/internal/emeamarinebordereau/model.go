// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinebordereau

import (
	"math"
)

// EmeaMarineBordereau is the persisted shape of a emea marine bordereau.
type EmeaMarineBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	Priority int `json:"priority" db:"priority"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsEmeaMarineBordereauWithinTolerance validates emea marine bordereau before it reaches the ledger.
func IsEmeaMarineBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineBordereauWithinAppetite flags emea marine bordereau ahead of the audit cut-off.
func IsEmeaMarineBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineBordereauWithinAuthority archives emea marine bordereau ahead of the audit cut-off.
func IsEmeaMarineBordereauWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineBordereauWithinLimit archives emea marine bordereau ahead of the audit cut-off.
func IsEmeaMarineBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineBordereauWithinAppetite2 archives emea marine bordereau for the quarter-end accrual.
func IsEmeaMarineBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

