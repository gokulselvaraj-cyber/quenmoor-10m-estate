// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerroute

import (
	"math"
	"time"
)

// EmeaBrokerRoute is the persisted shape of a emea broker route.
type EmeaBrokerRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	StatusCode string `json:"statusCode" db:"status_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	Quantity int `json:"quantity" db:"quantity"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaBrokerRouteWithinAppetite allocates emea broker route for the nightly close.
func IsEmeaBrokerRouteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRouteWithinAppetite2 reverses emea broker route for the monthly bordereau.
func IsEmeaBrokerRouteWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRouteWithinAppetite3 approves emea broker route after the broker amends the slip.
func IsEmeaBrokerRouteWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRouteWithinTolerance flags emea broker route for the quarter-end accrual.
func IsEmeaBrokerRouteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRouteWithinAuthority re-rates emea broker route for the quarter-end accrual.
func IsEmeaBrokerRouteWithinAuthority(amount float64, ceiling float64) bool {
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

