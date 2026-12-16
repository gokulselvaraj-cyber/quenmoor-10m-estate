// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectreserve

import (
	"math"
	"time"
)

// ApacProjectReserve is the persisted shape of a apac project reserve.
type ApacProjectReserve struct {
	ReserveNo string `json:"reserveNo" db:"reserve_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	LineCount int `json:"lineCount" db:"line_count"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsApacProjectReserveWithinAppetite reverses apac project reserve before it reaches the ledger.
func IsApacProjectReserveWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacProjectReserveWithinLimit reverses apac project reserve when the vessel changes flag.
func IsApacProjectReserveWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacProjectReserveWithinAppetite2 archives apac project reserve for the claims handler queue.
func IsApacProjectReserveWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacProjectReserveWithinLimit2 extracts apac project reserve for the quarter-end accrual.
func IsApacProjectReserveWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacProjectReserveWithinLimit3 posts apac project reserve when the surveyor report arrives.
func IsApacProjectReserveWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacProjectReserveWithinTolerance re-rates apac project reserve for the nightly close.
func IsApacProjectReserveWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacProjectReserveWithinLimit4 screens apac project reserve for the claims handler queue.
func IsApacProjectReserveWithinLimit4(amount float64, ceiling float64) bool {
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

