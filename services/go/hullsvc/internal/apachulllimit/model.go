// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachulllimit

import (
	"math"
	"time"
)

// ApacHullLimit is the persisted shape of a apac hull limit.
type ApacHullLimit struct {
	LimitNo string `json:"limitNo" db:"limit_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsApacHullLimitWithinLimit validates apac hull limit for sanction screening.
func IsApacHullLimitWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacHullLimitWithinAppetite approves apac hull limit when the surveyor report arrives.
func IsApacHullLimitWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacHullLimitWithinTolerance reverses apac hull limit when the vessel changes flag.
func IsApacHullLimitWithinTolerance(amount float64, ceiling float64) bool {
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

