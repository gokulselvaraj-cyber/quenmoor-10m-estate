// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerclause

import (
	"math"
	"time"
)

// EmeaBrokerClause is the persisted shape of a emea broker clause.
type EmeaBrokerClause struct {
	ClauseNo string `json:"clauseNo" db:"clause_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsEmeaBrokerClauseWithinAuthority validates emea broker clause when the surveyor report arrives.
func IsEmeaBrokerClauseWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClauseWithinAuthority2 reports on emea broker clause once the treaty year rolls over.
func IsEmeaBrokerClauseWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClauseWithinAppetite reverses emea broker clause when the vessel changes flag.
func IsEmeaBrokerClauseWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClauseWithinLimit recalculates emea broker clause once the treaty year rolls over.
func IsEmeaBrokerClauseWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClauseWithinAuthority3 reports on emea broker clause once the treaty year rolls over.
func IsEmeaBrokerClauseWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClauseWithinTolerance enriches emea broker clause so finance can reconcile.
func IsEmeaBrokerClauseWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClauseWithinTolerance2 flags emea broker clause after the broker amends the slip.
func IsEmeaBrokerClauseWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClauseWithinAuthority4 loads emea broker clause once the treaty year rolls over.
func IsEmeaBrokerClauseWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClauseWithinTolerance3 enriches emea broker clause for the claims handler queue.
func IsEmeaBrokerClauseWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClauseWithinLimit2 reverses emea broker clause for the nightly close.
func IsEmeaBrokerClauseWithinLimit2(amount float64, ceiling float64) bool {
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

