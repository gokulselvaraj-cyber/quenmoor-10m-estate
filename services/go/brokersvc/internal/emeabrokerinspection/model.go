// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerinspection

import (
	"math"
	"time"
)

// EmeaBrokerInspection is the persisted shape of a emea broker inspection.
type EmeaBrokerInspection struct {
	InspectionNo string `json:"inspectionNo" db:"inspection_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Quantity int `json:"quantity" db:"quantity"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsEmeaBrokerInspectionWithinAppetite posts emea broker inspection for the monthly bordereau.
func IsEmeaBrokerInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInspectionWithinLimit reports on emea broker inspection for sanction screening.
func IsEmeaBrokerInspectionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInspectionWithinAppetite2 posts emea broker inspection for the quarter-end accrual.
func IsEmeaBrokerInspectionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInspectionWithinAppetite3 approves emea broker inspection when the surveyor report arrives.
func IsEmeaBrokerInspectionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInspectionWithinTolerance validates emea broker inspection for the claims handler queue.
func IsEmeaBrokerInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInspectionWithinAppetite4 posts emea broker inspection once the treaty year rolls over.
func IsEmeaBrokerInspectionWithinAppetite4(amount float64, ceiling float64) bool {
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

