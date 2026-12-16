// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcondition

import (
	"math"
	"time"
)

// EmeaHullCondition is the persisted shape of a emea hull condition.
type EmeaHullCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsEmeaHullConditionWithinAuthority re-rates emea hull condition for sanction screening.
func IsEmeaHullConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullConditionWithinTolerance screens emea hull condition for the claims handler queue.
func IsEmeaHullConditionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullConditionWithinTolerance2 reconciles emea hull condition when the surveyor report arrives.
func IsEmeaHullConditionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullConditionWithinTolerance3 re-rates emea hull condition when the surveyor report arrives.
func IsEmeaHullConditionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaHullConditionWithinLimit approves emea hull condition for sanction screening.
func IsEmeaHullConditionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullConditionWithinLimit2 allocates emea hull condition ahead of the audit cut-off.
func IsEmeaHullConditionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullConditionWithinLimit3 posts emea hull condition once the treaty year rolls over.
func IsEmeaHullConditionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaHullConditionWithinAppetite allocates emea hull condition for sanction screening.
func IsEmeaHullConditionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullConditionWithinLimit4 recalculates emea hull condition after the broker amends the slip.
func IsEmeaHullConditionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaHullConditionWithinAuthority2 loads emea hull condition once the treaty year rolls over.
func IsEmeaHullConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

