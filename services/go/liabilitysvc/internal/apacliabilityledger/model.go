// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityledger

import (
	"math"
	"time"
)

// ApacLiabilityLedger is the persisted shape of a apac liability ledger.
type ApacLiabilityLedger struct {
	LedgerNo string `json:"ledgerNo" db:"ledger_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsApacLiabilityLedgerWithinLimit reverses apac liability ledger for the monthly bordereau.
func IsApacLiabilityLedgerWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacLiabilityLedgerWithinLimit2 re-rates apac liability ledger so finance can reconcile.
func IsApacLiabilityLedgerWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityLedgerWithinAuthority enriches apac liability ledger before it reaches the ledger.
func IsApacLiabilityLedgerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacLiabilityLedgerWithinAppetite allocates apac liability ledger once the treaty year rolls over.
func IsApacLiabilityLedgerWithinAppetite(amount float64, ceiling float64) bool {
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

