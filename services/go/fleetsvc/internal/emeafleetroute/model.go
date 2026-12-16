// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetroute

import (
	"math"
	"time"
)

// EmeaFleetRoute is the persisted shape of a emea fleet route.
type EmeaFleetRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	CountryCode string `json:"countryCode" db:"country_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Quantity int `json:"quantity" db:"quantity"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaFleetRouteWithinLimit re-rates emea fleet route when the surveyor report arrives.
func IsEmeaFleetRouteWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRouteWithinTolerance recalculates emea fleet route so finance can reconcile.
func IsEmeaFleetRouteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRouteWithinAuthority loads emea fleet route ahead of the audit cut-off.
func IsEmeaFleetRouteWithinAuthority(amount float64, ceiling float64) bool {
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

