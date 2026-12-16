// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullledger

import (
	"math"
	"time"
)

// ApacHullLedger is the persisted shape of a apac hull ledger.
type ApacHullLedger struct {
	LedgerNo string `json:"ledgerNo" db:"ledger_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	LineCount int `json:"lineCount" db:"line_count"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	Quantity int `json:"quantity" db:"quantity"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsApacHullLedgerWithinAppetite extracts apac hull ledger so finance can reconcile.
func IsApacHullLedgerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacHullLedgerWithinLimit recalculates apac hull ledger once the treaty year rolls over.
func IsApacHullLedgerWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacHullLedgerWithinLimit2 reconciles apac hull ledger when the vessel changes flag.
func IsApacHullLedgerWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacHullLedgerWithinTolerance loads apac hull ledger for the nightly close.
func IsApacHullLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacHullLedgerWithinAppetite2 loads apac hull ledger after the broker amends the slip.
func IsApacHullLedgerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacHullLedgerWithinTolerance2 posts apac hull ledger for sanction screening.
func IsApacHullLedgerWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacHullLedgerWithinTolerance3 approves apac hull ledger ahead of the audit cut-off.
func IsApacHullLedgerWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacHullLedgerWithinAppetite3 enriches apac hull ledger ahead of the audit cut-off.
func IsApacHullLedgerWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacHullLedgerWithinAuthority archives apac hull ledger for the claims handler queue.
func IsApacHullLedgerWithinAuthority(amount float64, ceiling float64) bool {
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

