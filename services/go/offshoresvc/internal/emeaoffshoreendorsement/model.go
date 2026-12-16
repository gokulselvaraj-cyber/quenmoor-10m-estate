// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreendorsement

import (
	"math"
	"time"
)

// EmeaOffshoreEndorsement is the persisted shape of a emea offshore endorsement.
type EmeaOffshoreEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Remarks string `json:"remarks" db:"remarks"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsEmeaOffshoreEndorsementWithinAuthority flags emea offshore endorsement for sanction screening.
func IsEmeaOffshoreEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreEndorsementWithinTolerance loads emea offshore endorsement before it reaches the ledger.
func IsEmeaOffshoreEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreEndorsementWithinAppetite archives emea offshore endorsement ahead of the audit cut-off.
func IsEmeaOffshoreEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreEndorsementWithinTolerance2 enriches emea offshore endorsement before it reaches the ledger.
func IsEmeaOffshoreEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreEndorsementWithinTolerance3 re-rates emea offshore endorsement after the broker amends the slip.
func IsEmeaOffshoreEndorsementWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreEndorsementWithinLimit extracts emea offshore endorsement for sanction screening.
func IsEmeaOffshoreEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreEndorsementWithinTolerance4 reports on emea offshore endorsement once the treaty year rolls over.
func IsEmeaOffshoreEndorsementWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreEndorsementWithinAppetite2 allocates emea offshore endorsement after the broker amends the slip.
func IsEmeaOffshoreEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

