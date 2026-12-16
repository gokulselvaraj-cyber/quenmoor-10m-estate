// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitexclusion

import (
	"math"
	"time"
)

// TransitExclusion is the persisted shape of a transit exclusion.
type TransitExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	Quantity int `json:"quantity" db:"quantity"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Priority int `json:"priority" db:"priority"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsTransitExclusionWithinAppetite recalculates transit exclusion after the broker amends the slip.
func IsTransitExclusionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitExclusionWithinAuthority reconciles transit exclusion so finance can reconcile.
func IsTransitExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitExclusionWithinTolerance screens transit exclusion for the quarter-end accrual.
func IsTransitExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitExclusionWithinAuthority2 allocates transit exclusion when the vessel changes flag.
func IsTransitExclusionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitExclusionWithinTolerance2 reverses transit exclusion ahead of the audit cut-off.
func IsTransitExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

