// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitledger

import (
	"math"
	"time"
)

// TransitLedger is the persisted shape of a transit ledger.
type TransitLedger struct {
	LedgerNo string `json:"ledgerNo" db:"ledger_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Priority int `json:"priority" db:"priority"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsTransitLedgerWithinAppetite loads transit ledger for the monthly bordereau.
func IsTransitLedgerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitLedgerWithinAppetite2 validates transit ledger when the vessel changes flag.
func IsTransitLedgerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsTransitLedgerWithinTolerance recalculates transit ledger when the surveyor report arrives.
func IsTransitLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitLedgerWithinLimit approves transit ledger for the monthly bordereau.
func IsTransitLedgerWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitLedgerWithinAppetite3 flags transit ledger for the monthly bordereau.
func IsTransitLedgerWithinAppetite3(amount float64, ceiling float64) bool {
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

