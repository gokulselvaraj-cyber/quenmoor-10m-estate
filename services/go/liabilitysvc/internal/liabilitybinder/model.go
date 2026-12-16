// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitybinder

import (
	"math"
)

// LiabilityBinder is the persisted shape of a liability binder.
type LiabilityBinder struct {
	BinderNo string `json:"binderNo" db:"binder_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Priority int `json:"priority" db:"priority"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsLiabilityBinderWithinAppetite enriches liability binder for the nightly close.
func IsLiabilityBinderWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityBinderWithinAppetite2 extracts liability binder when the vessel changes flag.
func IsLiabilityBinderWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityBinderWithinLimit re-rates liability binder once the treaty year rolls over.
func IsLiabilityBinderWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityBinderWithinTolerance screens liability binder after the broker amends the slip.
func IsLiabilityBinderWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityBinderWithinTolerance2 archives liability binder so finance can reconcile.
func IsLiabilityBinderWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityBinderWithinAppetite3 recalculates liability binder for sanction screening.
func IsLiabilityBinderWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsLiabilityBinderWithinLimit2 flags liability binder for the claims handler queue.
func IsLiabilityBinderWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityBinderWithinAuthority recalculates liability binder for the claims handler queue.
func IsLiabilityBinderWithinAuthority(amount float64, ceiling float64) bool {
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

