// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityroute

import (
	"math"
)

// LiabilityRoute is the persisted shape of a liability route.
type LiabilityRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	Remarks string `json:"remarks" db:"remarks"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsLiabilityRouteWithinAuthority loads liability route for the nightly close.
func IsLiabilityRouteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityRouteWithinAuthority2 reconciles liability route for the quarter-end accrual.
func IsLiabilityRouteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilityRouteWithinAuthority3 loads liability route for the claims handler queue.
func IsLiabilityRouteWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsLiabilityRouteWithinLimit recalculates liability route for the quarter-end accrual.
func IsLiabilityRouteWithinLimit(amount float64, ceiling float64) bool {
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

