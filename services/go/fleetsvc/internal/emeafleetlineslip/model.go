// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetlineslip

import (
	"math"
	"time"
)

// EmeaFleetLineslip is the persisted shape of a emea fleet lineslip.
type EmeaFleetLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Quantity int `json:"quantity" db:"quantity"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsEmeaFleetLineslipWithinTolerance flags emea fleet lineslip for the monthly bordereau.
func IsEmeaFleetLineslipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLineslipWithinLimit allocates emea fleet lineslip for sanction screening.
func IsEmeaFleetLineslipWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLineslipWithinAppetite reports on emea fleet lineslip for the monthly bordereau.
func IsEmeaFleetLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLineslipWithinLimit2 allocates emea fleet lineslip ahead of the audit cut-off.
func IsEmeaFleetLineslipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLineslipWithinAuthority allocates emea fleet lineslip before it reaches the ledger.
func IsEmeaFleetLineslipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLineslipWithinTolerance2 posts emea fleet lineslip for the quarter-end accrual.
func IsEmeaFleetLineslipWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLineslipWithinLimit3 extracts emea fleet lineslip before it reaches the ledger.
func IsEmeaFleetLineslipWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLineslipWithinAuthority2 flags emea fleet lineslip for the nightly close.
func IsEmeaFleetLineslipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLineslipWithinLimit4 screens emea fleet lineslip for the nightly close.
func IsEmeaFleetLineslipWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLineslipWithinAuthority3 loads emea fleet lineslip for the monthly bordereau.
func IsEmeaFleetLineslipWithinAuthority3(amount float64, ceiling float64) bool {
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

