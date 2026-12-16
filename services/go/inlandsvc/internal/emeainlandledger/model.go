// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandledger

import (
	"math"
	"time"
)

// EmeaInlandLedger is the persisted shape of a emea inland ledger.
type EmeaInlandLedger struct {
	LedgerNo string `json:"ledgerNo" db:"ledger_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsEmeaInlandLedgerWithinAppetite re-rates emea inland ledger when the surveyor report arrives.
func IsEmeaInlandLedgerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandLedgerWithinAuthority allocates emea inland ledger for the monthly bordereau.
func IsEmeaInlandLedgerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandLedgerWithinAppetite2 re-rates emea inland ledger for the quarter-end accrual.
func IsEmeaInlandLedgerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandLedgerWithinAuthority2 flags emea inland ledger for the quarter-end accrual.
func IsEmeaInlandLedgerWithinAuthority2(amount float64, ceiling float64) bool {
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

