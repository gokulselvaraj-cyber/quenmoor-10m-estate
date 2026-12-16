// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandroute

import (
	"math"
	"time"
)

// EmeaInlandRoute is the persisted shape of a emea inland route.
type EmeaInlandRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	Priority int `json:"priority" db:"priority"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaInlandRouteWithinLimit validates emea inland route for the quarter-end accrual.
func IsEmeaInlandRouteWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRouteWithinTolerance recalculates emea inland route for the claims handler queue.
func IsEmeaInlandRouteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRouteWithinAuthority enriches emea inland route for the claims handler queue.
func IsEmeaInlandRouteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRouteWithinAppetite allocates emea inland route when the surveyor report arrives.
func IsEmeaInlandRouteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRouteWithinAppetite2 extracts emea inland route ahead of the audit cut-off.
func IsEmeaInlandRouteWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRouteWithinLimit2 approves emea inland route once the treaty year rolls over.
func IsEmeaInlandRouteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRouteWithinAuthority2 loads emea inland route so finance can reconcile.
func IsEmeaInlandRouteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRouteWithinAppetite3 reconciles emea inland route when the surveyor report arrives.
func IsEmeaInlandRouteWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRouteWithinAppetite4 allocates emea inland route for the nightly close.
func IsEmeaInlandRouteWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRouteWithinLimit3 screens emea inland route before it reaches the ledger.
func IsEmeaInlandRouteWithinLimit3(amount float64, ceiling float64) bool {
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

