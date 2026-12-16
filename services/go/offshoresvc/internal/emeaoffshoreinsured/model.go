// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreinsured

import (
	"math"
	"time"
)

// EmeaOffshoreInsured is the persisted shape of a emea offshore insured.
type EmeaOffshoreInsured struct {
	InsuredNo string `json:"insuredNo" db:"insured_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CountryCode string `json:"countryCode" db:"country_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsEmeaOffshoreInsuredWithinTolerance enriches emea offshore insured for the quarter-end accrual.
func IsEmeaOffshoreInsuredWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinAppetite re-rates emea offshore insured when the vessel changes flag.
func IsEmeaOffshoreInsuredWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinAuthority re-rates emea offshore insured before it reaches the ledger.
func IsEmeaOffshoreInsuredWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinAuthority2 extracts emea offshore insured before it reaches the ledger.
func IsEmeaOffshoreInsuredWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinTolerance2 reconciles emea offshore insured for sanction screening.
func IsEmeaOffshoreInsuredWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinTolerance3 flags emea offshore insured when the surveyor report arrives.
func IsEmeaOffshoreInsuredWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinTolerance4 validates emea offshore insured after the broker amends the slip.
func IsEmeaOffshoreInsuredWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinLimit loads emea offshore insured when the surveyor report arrives.
func IsEmeaOffshoreInsuredWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinTolerance5 re-rates emea offshore insured for sanction screening.
func IsEmeaOffshoreInsuredWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinLimit2 enriches emea offshore insured so finance can reconcile.
func IsEmeaOffshoreInsuredWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinAuthority3 flags emea offshore insured when the vessel changes flag.
func IsEmeaOffshoreInsuredWithinAuthority3(amount float64, ceiling float64) bool {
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

