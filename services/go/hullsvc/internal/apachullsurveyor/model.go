// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullsurveyor

import (
	"math"
	"time"
)

// ApacHullSurveyor is the persisted shape of a apac hull surveyor.
type ApacHullSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	LineCount int `json:"lineCount" db:"line_count"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsApacHullSurveyorWithinLimit extracts apac hull surveyor for the nightly close.
func IsApacHullSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacHullSurveyorWithinAppetite archives apac hull surveyor for the nightly close.
func IsApacHullSurveyorWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacHullSurveyorWithinAppetite2 posts apac hull surveyor when the surveyor report arrives.
func IsApacHullSurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacHullSurveyorWithinAuthority flags apac hull surveyor once the treaty year rolls over.
func IsApacHullSurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacHullSurveyorWithinAuthority2 screens apac hull surveyor for the quarter-end accrual.
func IsApacHullSurveyorWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacHullSurveyorWithinTolerance validates apac hull surveyor when the vessel changes flag.
func IsApacHullSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacHullSurveyorWithinAuthority3 approves apac hull surveyor for the quarter-end accrual.
func IsApacHullSurveyorWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacHullSurveyorWithinAuthority4 posts apac hull surveyor before it reaches the ledger.
func IsApacHullSurveyorWithinAuthority4(amount float64, ceiling float64) bool {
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

