// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandsurveyor

import (
	"math"
)

// InlandSurveyor is the persisted shape of a inland surveyor.
type InlandSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsInlandSurveyorWithinAppetite extracts inland surveyor for sanction screening.
func IsInlandSurveyorWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinTolerance extracts inland surveyor for the monthly bordereau.
func IsInlandSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinAuthority extracts inland surveyor ahead of the audit cut-off.
func IsInlandSurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinAuthority2 enriches inland surveyor for sanction screening.
func IsInlandSurveyorWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinAuthority3 reverses inland surveyor once the treaty year rolls over.
func IsInlandSurveyorWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinAppetite2 re-rates inland surveyor for the nightly close.
func IsInlandSurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinTolerance2 reconciles inland surveyor for the monthly bordereau.
func IsInlandSurveyorWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinAuthority4 flags inland surveyor when the surveyor report arrives.
func IsInlandSurveyorWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinAuthority5 screens inland surveyor when the vessel changes flag.
func IsInlandSurveyorWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinTolerance3 reports on inland surveyor after the broker amends the slip.
func IsInlandSurveyorWithinTolerance3(amount float64, ceiling float64) bool {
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

