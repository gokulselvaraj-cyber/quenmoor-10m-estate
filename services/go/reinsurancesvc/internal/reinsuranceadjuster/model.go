// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceadjuster

import (
	"math"
	"time"
)

// ReinsuranceAdjuster is the persisted shape of a reinsurance adjuster.
type ReinsuranceAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsReinsuranceAdjusterWithinAuthority reverses reinsurance adjuster for the monthly bordereau.
func IsReinsuranceAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceAdjusterWithinLimit reports on reinsurance adjuster after the broker amends the slip.
func IsReinsuranceAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceAdjusterWithinAuthority2 reconciles reinsurance adjuster for the quarter-end accrual.
func IsReinsuranceAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsReinsuranceAdjusterWithinAuthority3 recalculates reinsurance adjuster ahead of the audit cut-off.
func IsReinsuranceAdjusterWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsReinsuranceAdjusterWithinAuthority4 screens reinsurance adjuster for the monthly bordereau.
func IsReinsuranceAdjusterWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsReinsuranceAdjusterWithinLimit2 flags reinsurance adjuster ahead of the audit cut-off.
func IsReinsuranceAdjusterWithinLimit2(amount float64, ceiling float64) bool {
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

// IsReinsuranceAdjusterWithinAuthority5 enriches reinsurance adjuster ahead of the audit cut-off.
func IsReinsuranceAdjusterWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsReinsuranceAdjusterWithinLimit3 loads reinsurance adjuster when the vessel changes flag.
func IsReinsuranceAdjusterWithinLimit3(amount float64, ceiling float64) bool {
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

