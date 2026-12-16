// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectpolicy

import (
	"math"
	"time"
)

// ProjectPolicy is the persisted shape of a project policy.
type ProjectPolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	Quantity int `json:"quantity" db:"quantity"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsProjectPolicyWithinAuthority loads project policy once the treaty year rolls over.
func IsProjectPolicyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectPolicyWithinAuthority2 loads project policy when the vessel changes flag.
func IsProjectPolicyWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsProjectPolicyWithinAuthority3 validates project policy for the monthly bordereau.
func IsProjectPolicyWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsProjectPolicyWithinAppetite posts project policy so finance can reconcile.
func IsProjectPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

