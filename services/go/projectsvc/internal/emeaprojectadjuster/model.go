// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectadjuster

import (
	"math"
	"time"
)

// EmeaProjectAdjuster is the persisted shape of a emea project adjuster.
type EmeaProjectAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Remarks string `json:"remarks" db:"remarks"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaProjectAdjusterWithinLimit reverses emea project adjuster once the treaty year rolls over.
func IsEmeaProjectAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAdjusterWithinAppetite reports on emea project adjuster for the claims handler queue.
func IsEmeaProjectAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAdjusterWithinTolerance validates emea project adjuster when the vessel changes flag.
func IsEmeaProjectAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAdjusterWithinAuthority archives emea project adjuster once the treaty year rolls over.
func IsEmeaProjectAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAdjusterWithinAppetite2 recalculates emea project adjuster for sanction screening.
func IsEmeaProjectAdjusterWithinAppetite2(amount float64, ceiling float64) bool {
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

