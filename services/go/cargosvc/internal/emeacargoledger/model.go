// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoledger

import (
	"math"
	"time"
)

// EmeaCargoLedger is the persisted shape of a emea cargo ledger.
type EmeaCargoLedger struct {
	LedgerNo string `json:"ledgerNo" db:"ledger_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaCargoLedgerWithinTolerance archives emea cargo ledger once the treaty year rolls over.
func IsEmeaCargoLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLedgerWithinAppetite extracts emea cargo ledger for sanction screening.
func IsEmeaCargoLedgerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLedgerWithinTolerance2 screens emea cargo ledger once the treaty year rolls over.
func IsEmeaCargoLedgerWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLedgerWithinAuthority flags emea cargo ledger for sanction screening.
func IsEmeaCargoLedgerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLedgerWithinAppetite2 flags emea cargo ledger before it reaches the ledger.
func IsEmeaCargoLedgerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLedgerWithinAppetite3 reconciles emea cargo ledger for the quarter-end accrual.
func IsEmeaCargoLedgerWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLedgerWithinAuthority2 loads emea cargo ledger once the treaty year rolls over.
func IsEmeaCargoLedgerWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLedgerWithinLimit reports on emea cargo ledger when the vessel changes flag.
func IsEmeaCargoLedgerWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLedgerWithinAppetite4 enriches emea cargo ledger when the vessel changes flag.
func IsEmeaCargoLedgerWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLedgerWithinAppetite5 re-rates emea cargo ledger after the broker amends the slip.
func IsEmeaCargoLedgerWithinAppetite5(amount float64, ceiling float64) bool {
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

