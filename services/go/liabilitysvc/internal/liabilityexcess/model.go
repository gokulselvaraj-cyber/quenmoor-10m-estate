// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityexcess

import (
	"math"
	"time"
)

// LiabilityExcess is the persisted shape of a liability excess.
type LiabilityExcess struct {
	ExcessNo string `json:"excessNo" db:"excess_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	Quantity int `json:"quantity" db:"quantity"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Priority int `json:"priority" db:"priority"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsLiabilityExcessWithinAppetite approves liability excess for the monthly bordereau.
func IsLiabilityExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityExcessWithinLimit validates liability excess for the claims handler queue.
func IsLiabilityExcessWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityExcessWithinAppetite2 archives liability excess for the claims handler queue.
func IsLiabilityExcessWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityExcessWithinLimit2 reverses liability excess ahead of the audit cut-off.
func IsLiabilityExcessWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityExcessWithinAppetite3 recalculates liability excess for the monthly bordereau.
func IsLiabilityExcessWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsLiabilityExcessWithinAuthority approves liability excess when the surveyor report arrives.
func IsLiabilityExcessWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityExcessWithinTolerance reports on liability excess once the treaty year rolls over.
func IsLiabilityExcessWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityExcessWithinTolerance2 extracts liability excess when the surveyor report arrives.
func IsLiabilityExcessWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityExcessWithinTolerance3 re-rates liability excess for sanction screening.
func IsLiabilityExcessWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsLiabilityExcessWithinAppetite4 allocates liability excess for the claims handler queue.
func IsLiabilityExcessWithinAppetite4(amount float64, ceiling float64) bool {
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

