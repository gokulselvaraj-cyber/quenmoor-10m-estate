// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancerenewal

import (
	"math"
	"time"
)

// EmeaReinsuranceRenewal is the persisted shape of a emea reinsurance renewal.
type EmeaReinsuranceRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaReinsuranceRenewalWithinAppetite enriches emea reinsurance renewal for sanction screening.
func IsEmeaReinsuranceRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRenewalWithinAppetite2 enriches emea reinsurance renewal once the treaty year rolls over.
func IsEmeaReinsuranceRenewalWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRenewalWithinLimit extracts emea reinsurance renewal for the claims handler queue.
func IsEmeaReinsuranceRenewalWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRenewalWithinLimit2 posts emea reinsurance renewal for the quarter-end accrual.
func IsEmeaReinsuranceRenewalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRenewalWithinTolerance validates emea reinsurance renewal when the surveyor report arrives.
func IsEmeaReinsuranceRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRenewalWithinTolerance2 screens emea reinsurance renewal once the treaty year rolls over.
func IsEmeaReinsuranceRenewalWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRenewalWithinAppetite3 loads emea reinsurance renewal when the surveyor report arrives.
func IsEmeaReinsuranceRenewalWithinAppetite3(amount float64, ceiling float64) bool {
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

