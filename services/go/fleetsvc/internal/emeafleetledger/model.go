// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetledger

import (
	"math"
	"time"
)

// EmeaFleetLedger is the persisted shape of a emea fleet ledger.
type EmeaFleetLedger struct {
	LedgerNo string `json:"ledgerNo" db:"ledger_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsEmeaFleetLedgerWithinAuthority screens emea fleet ledger before it reaches the ledger.
func IsEmeaFleetLedgerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLedgerWithinAppetite archives emea fleet ledger for the quarter-end accrual.
func IsEmeaFleetLedgerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLedgerWithinTolerance extracts emea fleet ledger when the vessel changes flag.
func IsEmeaFleetLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

