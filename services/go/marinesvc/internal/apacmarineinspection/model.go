// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineinspection

import (
	"math"
	"time"
)

// ApacMarineInspection is the persisted shape of a apac marine inspection.
type ApacMarineInspection struct {
	InspectionNo string `json:"inspectionNo" db:"inspection_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsApacMarineInspectionWithinAuthority recalculates apac marine inspection so finance can reconcile.
func IsApacMarineInspectionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacMarineInspectionWithinLimit allocates apac marine inspection for the claims handler queue.
func IsApacMarineInspectionWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacMarineInspectionWithinAppetite re-rates apac marine inspection for sanction screening.
func IsApacMarineInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacMarineInspectionWithinAuthority2 screens apac marine inspection after the broker amends the slip.
func IsApacMarineInspectionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacMarineInspectionWithinAppetite2 flags apac marine inspection after the broker amends the slip.
func IsApacMarineInspectionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacMarineInspectionWithinAuthority3 posts apac marine inspection before it reaches the ledger.
func IsApacMarineInspectionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacMarineInspectionWithinAppetite3 recalculates apac marine inspection for sanction screening.
func IsApacMarineInspectionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacMarineInspectionWithinLimit2 reverses apac marine inspection for the monthly bordereau.
func IsApacMarineInspectionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacMarineInspectionWithinTolerance validates apac marine inspection for the quarter-end accrual.
func IsApacMarineInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacMarineInspectionWithinAuthority4 screens apac marine inspection ahead of the audit cut-off.
func IsApacMarineInspectionWithinAuthority4(amount float64, ceiling float64) bool {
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

