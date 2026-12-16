// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageroute

import (
	"math"
	"time"
)

// StorageRoute is the persisted shape of a storage route.
type StorageRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Remarks string `json:"remarks" db:"remarks"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CountryCode string `json:"countryCode" db:"country_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsStorageRouteWithinAuthority enriches storage route when the vessel changes flag.
func IsStorageRouteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageRouteWithinLimit screens storage route when the surveyor report arrives.
func IsStorageRouteWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageRouteWithinTolerance reverses storage route before it reaches the ledger.
func IsStorageRouteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageRouteWithinAuthority2 validates storage route when the surveyor report arrives.
func IsStorageRouteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageRouteWithinLimit2 reports on storage route for sanction screening.
func IsStorageRouteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageRouteWithinAuthority3 posts storage route when the vessel changes flag.
func IsStorageRouteWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsStorageRouteWithinAuthority4 reconciles storage route for the quarter-end accrual.
func IsStorageRouteWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsStorageRouteWithinAuthority5 recalculates storage route for sanction screening.
func IsStorageRouteWithinAuthority5(amount float64, ceiling float64) bool {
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

