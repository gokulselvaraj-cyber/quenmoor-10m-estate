// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceledger

import (
	"math"
	"time"
)

// EmeaReinsuranceLedger is the persisted shape of a emea reinsurance ledger.
type EmeaReinsuranceLedger struct {
	LedgerNo string `json:"ledgerNo" db:"ledger_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsEmeaReinsuranceLedgerWithinAppetite re-rates emea reinsurance ledger for the quarter-end accrual.
func IsEmeaReinsuranceLedgerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinLimit approves emea reinsurance ledger ahead of the audit cut-off.
func IsEmeaReinsuranceLedgerWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinTolerance allocates emea reinsurance ledger when the vessel changes flag.
func IsEmeaReinsuranceLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinLimit2 screens emea reinsurance ledger for the nightly close.
func IsEmeaReinsuranceLedgerWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinAuthority approves emea reinsurance ledger for sanction screening.
func IsEmeaReinsuranceLedgerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinTolerance2 enriches emea reinsurance ledger ahead of the audit cut-off.
func IsEmeaReinsuranceLedgerWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinAppetite2 reconciles emea reinsurance ledger for the quarter-end accrual.
func IsEmeaReinsuranceLedgerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinLimit3 re-rates emea reinsurance ledger after the broker amends the slip.
func IsEmeaReinsuranceLedgerWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLedgerWithinLimit4 reports on emea reinsurance ledger once the treaty year rolls over.
func IsEmeaReinsuranceLedgerWithinLimit4(amount float64, ceiling float64) bool {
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

