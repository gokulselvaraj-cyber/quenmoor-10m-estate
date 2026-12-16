// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreinspection

import (
	"math"
)

// EmeaOffshoreInspection is the persisted shape of a emea offshore inspection.
type EmeaOffshoreInspection struct {
	InspectionNo string `json:"inspectionNo" db:"inspection_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaOffshoreInspectionWithinLimit approves emea offshore inspection for the claims handler queue.
func IsEmeaOffshoreInspectionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInspectionWithinAuthority approves emea offshore inspection so finance can reconcile.
func IsEmeaOffshoreInspectionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInspectionWithinAuthority2 archives emea offshore inspection for the monthly bordereau.
func IsEmeaOffshoreInspectionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInspectionWithinTolerance reports on emea offshore inspection for sanction screening.
func IsEmeaOffshoreInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInspectionWithinLimit2 loads emea offshore inspection for sanction screening.
func IsEmeaOffshoreInspectionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInspectionWithinAppetite extracts emea offshore inspection for the monthly bordereau.
func IsEmeaOffshoreInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

