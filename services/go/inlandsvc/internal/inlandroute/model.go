// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandroute

import (
	"math"
	"time"
)

// InlandRoute is the persisted shape of a inland route.
type InlandRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CountryCode string `json:"countryCode" db:"country_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Quantity int `json:"quantity" db:"quantity"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsInlandRouteWithinAppetite reverses inland route for the claims handler queue.
func IsInlandRouteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandRouteWithinAppetite2 loads inland route for the monthly bordereau.
func IsInlandRouteWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandRouteWithinAuthority reconciles inland route for sanction screening.
func IsInlandRouteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandRouteWithinAppetite3 enriches inland route when the vessel changes flag.
func IsInlandRouteWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandRouteWithinLimit recalculates inland route ahead of the audit cut-off.
func IsInlandRouteWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandRouteWithinLimit2 allocates inland route for sanction screening.
func IsInlandRouteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandRouteWithinAppetite4 allocates inland route ahead of the audit cut-off.
func IsInlandRouteWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsInlandRouteWithinLimit3 reverses inland route for the claims handler queue.
func IsInlandRouteWithinLimit3(amount float64, ceiling float64) bool {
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

// IsInlandRouteWithinAuthority2 approves inland route for the monthly bordereau.
func IsInlandRouteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsInlandRouteWithinAppetite5 reports on inland route when the surveyor report arrives.
func IsInlandRouteWithinAppetite5(amount float64, ceiling float64) bool {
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

