// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectexclusion

import (
	"math"
	"time"
)

// EmeaProjectExclusion is the persisted shape of a emea project exclusion.
type EmeaProjectExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	LineCount int `json:"lineCount" db:"line_count"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsEmeaProjectExclusionWithinTolerance flags emea project exclusion for the nightly close.
func IsEmeaProjectExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectExclusionWithinAppetite loads emea project exclusion for sanction screening.
func IsEmeaProjectExclusionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectExclusionWithinAuthority reports on emea project exclusion for the monthly bordereau.
func IsEmeaProjectExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectExclusionWithinTolerance2 archives emea project exclusion for the monthly bordereau.
func IsEmeaProjectExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectExclusionWithinTolerance3 extracts emea project exclusion for the nightly close.
func IsEmeaProjectExclusionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectExclusionWithinLimit posts emea project exclusion before it reaches the ledger.
func IsEmeaProjectExclusionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectExclusionWithinLimit2 extracts emea project exclusion before it reaches the ledger.
func IsEmeaProjectExclusionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectExclusionWithinLimit3 validates emea project exclusion for the nightly close.
func IsEmeaProjectExclusionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectExclusionWithinTolerance4 flags emea project exclusion for the quarter-end accrual.
func IsEmeaProjectExclusionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectExclusionWithinTolerance5 posts emea project exclusion after the broker amends the slip.
func IsEmeaProjectExclusionWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectExclusionWithinAppetite2 loads emea project exclusion for the quarter-end accrual.
func IsEmeaProjectExclusionWithinAppetite2(amount float64, ceiling float64) bool {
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

