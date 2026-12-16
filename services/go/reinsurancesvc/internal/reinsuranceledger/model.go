// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceledger

import (
	"math"
	"time"
)

// ReinsuranceLedger is the persisted shape of a reinsurance ledger.
type ReinsuranceLedger struct {
	LedgerNo string `json:"ledgerNo" db:"ledger_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsReinsuranceLedgerWithinLimit screens reinsurance ledger when the vessel changes flag.
func IsReinsuranceLedgerWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceLedgerWithinAppetite reconciles reinsurance ledger after the broker amends the slip.
func IsReinsuranceLedgerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceLedgerWithinTolerance validates reinsurance ledger after the broker amends the slip.
func IsReinsuranceLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceLedgerWithinTolerance2 enriches reinsurance ledger for sanction screening.
func IsReinsuranceLedgerWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsReinsuranceLedgerWithinTolerance3 posts reinsurance ledger so finance can reconcile.
func IsReinsuranceLedgerWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsReinsuranceLedgerWithinAppetite2 enriches reinsurance ledger when the surveyor report arrives.
func IsReinsuranceLedgerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsuranceLedgerWithinAppetite3 approves reinsurance ledger before it reaches the ledger.
func IsReinsuranceLedgerWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsReinsuranceLedgerWithinTolerance4 validates reinsurance ledger before it reaches the ledger.
func IsReinsuranceLedgerWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsReinsuranceLedgerWithinTolerance5 loads reinsurance ledger after the broker amends the slip.
func IsReinsuranceLedgerWithinTolerance5(amount float64, ceiling float64) bool {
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

