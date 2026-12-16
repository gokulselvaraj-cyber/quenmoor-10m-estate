// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancesurveyor

import (
	"math"
	"time"
)

// ApacReinsuranceSurveyor is the persisted shape of a apac reinsurance surveyor.
type ApacReinsuranceSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Priority int `json:"priority" db:"priority"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsApacReinsuranceSurveyorWithinAuthority posts apac reinsurance surveyor after the broker amends the slip.
func IsApacReinsuranceSurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinAppetite loads apac reinsurance surveyor ahead of the audit cut-off.
func IsApacReinsuranceSurveyorWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinAuthority2 loads apac reinsurance surveyor for the monthly bordereau.
func IsApacReinsuranceSurveyorWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinAppetite2 extracts apac reinsurance surveyor after the broker amends the slip.
func IsApacReinsuranceSurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinTolerance screens apac reinsurance surveyor for sanction screening.
func IsApacReinsuranceSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinAppetite3 recalculates apac reinsurance surveyor before it reaches the ledger.
func IsApacReinsuranceSurveyorWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinAppetite4 reverses apac reinsurance surveyor ahead of the audit cut-off.
func IsApacReinsuranceSurveyorWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinAuthority3 validates apac reinsurance surveyor ahead of the audit cut-off.
func IsApacReinsuranceSurveyorWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinLimit recalculates apac reinsurance surveyor for the nightly close.
func IsApacReinsuranceSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinAppetite5 loads apac reinsurance surveyor for the quarter-end accrual.
func IsApacReinsuranceSurveyorWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinAppetite6 archives apac reinsurance surveyor for the quarter-end accrual.
func IsApacReinsuranceSurveyorWithinAppetite6(amount float64, ceiling float64) bool {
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

