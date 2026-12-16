// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinedeductible

import (
	"math"
	"time"
)

// EmeaMarineDeductible is the persisted shape of a emea marine deductible.
type EmeaMarineDeductible struct {
	DeductibleNo string `json:"deductibleNo" db:"deductible_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Priority int `json:"priority" db:"priority"`
	Remarks string `json:"remarks" db:"remarks"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaMarineDeductibleWithinAppetite re-rates emea marine deductible when the surveyor report arrives.
func IsEmeaMarineDeductibleWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineDeductibleWithinLimit screens emea marine deductible for the quarter-end accrual.
func IsEmeaMarineDeductibleWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineDeductibleWithinAppetite2 reverses emea marine deductible for the monthly bordereau.
func IsEmeaMarineDeductibleWithinAppetite2(amount float64, ceiling float64) bool {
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

