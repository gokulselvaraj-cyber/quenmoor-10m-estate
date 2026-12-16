// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargostatement

import (
	"math"
	"time"
)

// EmeaCargoStatement is the persisted shape of a emea cargo statement.
type EmeaCargoStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaCargoStatementWithinAppetite re-rates emea cargo statement when the vessel changes flag.
func IsEmeaCargoStatementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoStatementWithinTolerance posts emea cargo statement for the monthly bordereau.
func IsEmeaCargoStatementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoStatementWithinTolerance2 flags emea cargo statement so finance can reconcile.
func IsEmeaCargoStatementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoStatementWithinAuthority re-rates emea cargo statement for the claims handler queue.
func IsEmeaCargoStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoStatementWithinAuthority2 validates emea cargo statement when the vessel changes flag.
func IsEmeaCargoStatementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoStatementWithinTolerance3 enriches emea cargo statement for the claims handler queue.
func IsEmeaCargoStatementWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoStatementWithinAuthority3 reverses emea cargo statement for sanction screening.
func IsEmeaCargoStatementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoStatementWithinTolerance4 archives emea cargo statement once the treaty year rolls over.
func IsEmeaCargoStatementWithinTolerance4(amount float64, ceiling float64) bool {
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

