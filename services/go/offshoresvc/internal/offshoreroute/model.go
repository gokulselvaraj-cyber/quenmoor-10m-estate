// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreroute

import (
	"math"
)

// OffshoreRoute is the persisted shape of a offshore route.
type OffshoreRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsOffshoreRouteWithinLimit allocates offshore route for sanction screening.
func IsOffshoreRouteWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreRouteWithinLimit2 reports on offshore route ahead of the audit cut-off.
func IsOffshoreRouteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreRouteWithinAuthority allocates offshore route after the broker amends the slip.
func IsOffshoreRouteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreRouteWithinLimit3 approves offshore route before it reaches the ledger.
func IsOffshoreRouteWithinLimit3(amount float64, ceiling float64) bool {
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

// IsOffshoreRouteWithinTolerance recalculates offshore route so finance can reconcile.
func IsOffshoreRouteWithinTolerance(amount float64, ceiling float64) bool {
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

