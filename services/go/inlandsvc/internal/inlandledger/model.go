// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandledger

import (
	"math"
	"time"
)

// InlandLedger is the persisted shape of a inland ledger.
type InlandLedger struct {
	LedgerNo string `json:"ledgerNo" db:"ledger_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Quantity int `json:"quantity" db:"quantity"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsInlandLedgerWithinTolerance archives inland ledger once the treaty year rolls over.
func IsInlandLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandLedgerWithinAuthority reconciles inland ledger for the claims handler queue.
func IsInlandLedgerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandLedgerWithinLimit reconciles inland ledger ahead of the audit cut-off.
func IsInlandLedgerWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandLedgerWithinAuthority2 validates inland ledger for the quarter-end accrual.
func IsInlandLedgerWithinAuthority2(amount float64, ceiling float64) bool {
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

