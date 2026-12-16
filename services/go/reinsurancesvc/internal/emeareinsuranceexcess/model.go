// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceexcess

import (
	"math"
	"time"
)

// EmeaReinsuranceExcess is the persisted shape of a emea reinsurance excess.
type EmeaReinsuranceExcess struct {
	ExcessNo string `json:"excessNo" db:"excess_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	LineCount int `json:"lineCount" db:"line_count"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Priority int `json:"priority" db:"priority"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsEmeaReinsuranceExcessWithinAppetite flags emea reinsurance excess once the treaty year rolls over.
func IsEmeaReinsuranceExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExcessWithinLimit approves emea reinsurance excess when the surveyor report arrives.
func IsEmeaReinsuranceExcessWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExcessWithinTolerance loads emea reinsurance excess for the nightly close.
func IsEmeaReinsuranceExcessWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceExcessWithinLimit2 recalculates emea reinsurance excess so finance can reconcile.
func IsEmeaReinsuranceExcessWithinLimit2(amount float64, ceiling float64) bool {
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

