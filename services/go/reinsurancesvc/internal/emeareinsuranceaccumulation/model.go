// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceaccumulation

import (
	"math"
	"time"
)

// EmeaReinsuranceAccumulation is the persisted shape of a emea reinsurance accumulation.
type EmeaReinsuranceAccumulation struct {
	AccumulationNo string `json:"accumulationNo" db:"accumulation_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaReinsuranceAccumulationWithinLimit screens emea reinsurance accumulation once the treaty year rolls over.
func IsEmeaReinsuranceAccumulationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinLimit2 approves emea reinsurance accumulation before it reaches the ledger.
func IsEmeaReinsuranceAccumulationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinTolerance posts emea reinsurance accumulation when the vessel changes flag.
func IsEmeaReinsuranceAccumulationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinTolerance2 archives emea reinsurance accumulation once the treaty year rolls over.
func IsEmeaReinsuranceAccumulationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinAppetite reports on emea reinsurance accumulation ahead of the audit cut-off.
func IsEmeaReinsuranceAccumulationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinAuthority posts emea reinsurance accumulation for the nightly close.
func IsEmeaReinsuranceAccumulationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinTolerance3 archives emea reinsurance accumulation when the surveyor report arrives.
func IsEmeaReinsuranceAccumulationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinAppetite2 extracts emea reinsurance accumulation for the quarter-end accrual.
func IsEmeaReinsuranceAccumulationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinAppetite3 re-rates emea reinsurance accumulation so finance can reconcile.
func IsEmeaReinsuranceAccumulationWithinAppetite3(amount float64, ceiling float64) bool {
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

