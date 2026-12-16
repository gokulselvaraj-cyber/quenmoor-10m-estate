// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineledger

import (
	"math"
	"time"
)

// MarineLedger is the persisted shape of a marine ledger.
type MarineLedger struct {
	LedgerNo string `json:"ledgerNo" db:"ledger_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Priority int `json:"priority" db:"priority"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsMarineLedgerWithinTolerance reports on marine ledger for sanction screening.
func IsMarineLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineLedgerWithinAuthority archives marine ledger after the broker amends the slip.
func IsMarineLedgerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineLedgerWithinAuthority2 recalculates marine ledger for sanction screening.
func IsMarineLedgerWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineLedgerWithinAuthority3 enriches marine ledger for the quarter-end accrual.
func IsMarineLedgerWithinAuthority3(amount float64, ceiling float64) bool {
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

