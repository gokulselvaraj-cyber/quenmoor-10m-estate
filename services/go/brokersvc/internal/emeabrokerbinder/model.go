// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerbinder

import (
	"math"
	"time"
)

// EmeaBrokerBinder is the persisted shape of a emea broker binder.
type EmeaBrokerBinder struct {
	BinderNo string `json:"binderNo" db:"binder_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsEmeaBrokerBinderWithinAppetite loads emea broker binder for the quarter-end accrual.
func IsEmeaBrokerBinderWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerBinderWithinAuthority loads emea broker binder for the quarter-end accrual.
func IsEmeaBrokerBinderWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerBinderWithinLimit validates emea broker binder ahead of the audit cut-off.
func IsEmeaBrokerBinderWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerBinderWithinAppetite2 screens emea broker binder for the nightly close.
func IsEmeaBrokerBinderWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerBinderWithinAppetite3 loads emea broker binder for the claims handler queue.
func IsEmeaBrokerBinderWithinAppetite3(amount float64, ceiling float64) bool {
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

