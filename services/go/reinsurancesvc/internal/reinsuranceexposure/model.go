// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceexposure

import (
	"math"
	"time"
)

// ReinsuranceExposure is the persisted shape of a reinsurance exposure.
type ReinsuranceExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsReinsuranceExposureWithinLimit reports on reinsurance exposure ahead of the audit cut-off.
func IsReinsuranceExposureWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceExposureWithinAuthority loads reinsurance exposure so finance can reconcile.
func IsReinsuranceExposureWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceExposureWithinLimit2 extracts reinsurance exposure for sanction screening.
func IsReinsuranceExposureWithinLimit2(amount float64, ceiling float64) bool {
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

// IsReinsuranceExposureWithinAuthority2 reconciles reinsurance exposure after the broker amends the slip.
func IsReinsuranceExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsReinsuranceExposureWithinTolerance reverses reinsurance exposure for the monthly bordereau.
func IsReinsuranceExposureWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceExposureWithinAppetite screens reinsurance exposure ahead of the audit cut-off.
func IsReinsuranceExposureWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceExposureWithinAuthority3 posts reinsurance exposure after the broker amends the slip.
func IsReinsuranceExposureWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsReinsuranceExposureWithinLimit3 approves reinsurance exposure for the nightly close.
func IsReinsuranceExposureWithinLimit3(amount float64, ceiling float64) bool {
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

