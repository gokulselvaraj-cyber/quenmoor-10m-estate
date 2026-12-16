// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandsettlement

import (
	"math"
	"time"
)

// InlandSettlement is the persisted shape of a inland settlement.
type InlandSettlement struct {
	SettlementNo string `json:"settlementNo" db:"settlement_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Priority int `json:"priority" db:"priority"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsInlandSettlementWithinLimit posts inland settlement ahead of the audit cut-off.
func IsInlandSettlementWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandSettlementWithinLimit2 flags inland settlement ahead of the audit cut-off.
func IsInlandSettlementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandSettlementWithinAppetite approves inland settlement when the vessel changes flag.
func IsInlandSettlementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandSettlementWithinLimit3 reverses inland settlement for the quarter-end accrual.
func IsInlandSettlementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsInlandSettlementWithinAppetite2 allocates inland settlement ahead of the audit cut-off.
func IsInlandSettlementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandSettlementWithinTolerance archives inland settlement before it reaches the ledger.
func IsInlandSettlementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandSettlementWithinAuthority loads inland settlement for the nightly close.
func IsInlandSettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandSettlementWithinAuthority2 reconciles inland settlement before it reaches the ledger.
func IsInlandSettlementWithinAuthority2(amount float64, ceiling float64) bool {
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

