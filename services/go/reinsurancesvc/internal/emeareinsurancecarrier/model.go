// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecarrier

import (
	"math"
)

// EmeaReinsuranceCarrier is the persisted shape of a emea reinsurance carrier.
type EmeaReinsuranceCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsEmeaReinsuranceCarrierWithinTolerance loads emea reinsurance carrier for the monthly bordereau.
func IsEmeaReinsuranceCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCarrierWithinTolerance2 flags emea reinsurance carrier once the treaty year rolls over.
func IsEmeaReinsuranceCarrierWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCarrierWithinAuthority validates emea reinsurance carrier so finance can reconcile.
func IsEmeaReinsuranceCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCarrierWithinAppetite enriches emea reinsurance carrier for the monthly bordereau.
func IsEmeaReinsuranceCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCarrierWithinAuthority2 reverses emea reinsurance carrier for the quarter-end accrual.
func IsEmeaReinsuranceCarrierWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCarrierWithinAppetite2 archives emea reinsurance carrier before it reaches the ledger.
func IsEmeaReinsuranceCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCarrierWithinTolerance3 screens emea reinsurance carrier for the claims handler queue.
func IsEmeaReinsuranceCarrierWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCarrierWithinTolerance4 approves emea reinsurance carrier for the claims handler queue.
func IsEmeaReinsuranceCarrierWithinTolerance4(amount float64, ceiling float64) bool {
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

