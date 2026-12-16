// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancerate

import (
	"math"
	"time"
)

// ReinsuranceRate is the persisted shape of a reinsurance rate.
type ReinsuranceRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsReinsuranceRateWithinAppetite loads reinsurance rate when the vessel changes flag.
func IsReinsuranceRateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceRateWithinLimit reconciles reinsurance rate once the treaty year rolls over.
func IsReinsuranceRateWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceRateWithinLimit2 re-rates reinsurance rate when the surveyor report arrives.
func IsReinsuranceRateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsReinsuranceRateWithinLimit3 reports on reinsurance rate when the surveyor report arrives.
func IsReinsuranceRateWithinLimit3(amount float64, ceiling float64) bool {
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

// IsReinsuranceRateWithinAppetite2 extracts reinsurance rate when the vessel changes flag.
func IsReinsuranceRateWithinAppetite2(amount float64, ceiling float64) bool {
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

