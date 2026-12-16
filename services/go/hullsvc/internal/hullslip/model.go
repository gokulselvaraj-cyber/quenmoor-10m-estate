// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullslip

import (
	"math"
	"time"
)

// HullSlip is the persisted shape of a hull slip.
type HullSlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsHullSlipWithinLimit loads hull slip so finance can reconcile.
func IsHullSlipWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullSlipWithinLimit2 loads hull slip when the surveyor report arrives.
func IsHullSlipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsHullSlipWithinAppetite re-rates hull slip ahead of the audit cut-off.
func IsHullSlipWithinAppetite(amount float64, ceiling float64) bool {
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

