// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitysalvage

import (
	"math"
)

// EmeaLiabilitySalvage is the persisted shape of a emea liability salvage.
type EmeaLiabilitySalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsEmeaLiabilitySalvageWithinTolerance validates emea liability salvage when the vessel changes flag.
func IsEmeaLiabilitySalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySalvageWithinLimit posts emea liability salvage for the quarter-end accrual.
func IsEmeaLiabilitySalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySalvageWithinAppetite archives emea liability salvage for the monthly bordereau.
func IsEmeaLiabilitySalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySalvageWithinTolerance2 extracts emea liability salvage for the quarter-end accrual.
func IsEmeaLiabilitySalvageWithinTolerance2(amount float64, ceiling float64) bool {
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

