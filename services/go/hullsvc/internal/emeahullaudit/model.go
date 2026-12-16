// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullaudit

import (
	"math"
)

// EmeaHullAudit is the persisted shape of a emea hull audit.
type EmeaHullAudit struct {
	AuditNo string `json:"auditNo" db:"audit_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsEmeaHullAuditWithinTolerance approves emea hull audit for the nightly close.
func IsEmeaHullAuditWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullAuditWithinTolerance2 posts emea hull audit for the quarter-end accrual.
func IsEmeaHullAuditWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullAuditWithinLimit re-rates emea hull audit when the surveyor report arrives.
func IsEmeaHullAuditWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullAuditWithinTolerance3 recalculates emea hull audit when the vessel changes flag.
func IsEmeaHullAuditWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaHullAuditWithinLimit2 extracts emea hull audit after the broker amends the slip.
func IsEmeaHullAuditWithinLimit2(amount float64, ceiling float64) bool {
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

