// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreroute

import (
	"math"
	"time"
)

// EmeaOffshoreRoute is the persisted shape of a emea offshore route.
type EmeaOffshoreRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Remarks string `json:"remarks" db:"remarks"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsEmeaOffshoreRouteWithinLimit screens emea offshore route once the treaty year rolls over.
func IsEmeaOffshoreRouteWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRouteWithinAuthority reverses emea offshore route for the monthly bordereau.
func IsEmeaOffshoreRouteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRouteWithinLimit2 allocates emea offshore route for the nightly close.
func IsEmeaOffshoreRouteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRouteWithinAppetite allocates emea offshore route ahead of the audit cut-off.
func IsEmeaOffshoreRouteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRouteWithinAppetite2 posts emea offshore route when the surveyor report arrives.
func IsEmeaOffshoreRouteWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRouteWithinAppetite3 validates emea offshore route ahead of the audit cut-off.
func IsEmeaOffshoreRouteWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRouteWithinLimit3 extracts emea offshore route before it reaches the ledger.
func IsEmeaOffshoreRouteWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRouteWithinAuthority2 loads emea offshore route when the vessel changes flag.
func IsEmeaOffshoreRouteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRouteWithinTolerance re-rates emea offshore route so finance can reconcile.
func IsEmeaOffshoreRouteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRouteWithinAppetite4 re-rates emea offshore route so finance can reconcile.
func IsEmeaOffshoreRouteWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRouteWithinAuthority3 re-rates emea offshore route for sanction screening.
func IsEmeaOffshoreRouteWithinAuthority3(amount float64, ceiling float64) bool {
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

