// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstorageroute

import (
	"math"
	"time"
)

// ApacStorageRoute is the persisted shape of a apac storage route.
type ApacStorageRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsApacStorageRouteWithinLimit validates apac storage route for the claims handler queue.
func IsApacStorageRouteWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacStorageRouteWithinAuthority validates apac storage route when the vessel changes flag.
func IsApacStorageRouteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacStorageRouteWithinLimit2 reverses apac storage route when the vessel changes flag.
func IsApacStorageRouteWithinLimit2(amount float64, ceiling float64) bool {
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

