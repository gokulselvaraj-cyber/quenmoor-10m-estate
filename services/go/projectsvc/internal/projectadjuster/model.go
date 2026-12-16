// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectadjuster

import (
	"math"
	"time"
)

// ProjectAdjuster is the persisted shape of a project adjuster.
type ProjectAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	Quantity int `json:"quantity" db:"quantity"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsProjectAdjusterWithinTolerance enriches project adjuster after the broker amends the slip.
func IsProjectAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectAdjusterWithinLimit approves project adjuster ahead of the audit cut-off.
func IsProjectAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectAdjusterWithinAuthority archives project adjuster so finance can reconcile.
func IsProjectAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectAdjusterWithinTolerance2 enriches project adjuster when the vessel changes flag.
func IsProjectAdjusterWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectAdjusterWithinAppetite approves project adjuster for sanction screening.
func IsProjectAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectAdjusterWithinAppetite2 extracts project adjuster ahead of the audit cut-off.
func IsProjectAdjusterWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsProjectAdjusterWithinAppetite3 reverses project adjuster after the broker amends the slip.
func IsProjectAdjusterWithinAppetite3(amount float64, ceiling float64) bool {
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

