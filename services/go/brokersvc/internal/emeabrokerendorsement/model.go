// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerendorsement

import (
	"math"
	"time"
)

// EmeaBrokerEndorsement is the persisted shape of a emea broker endorsement.
type EmeaBrokerEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
}

// IsEmeaBrokerEndorsementWithinTolerance reconciles emea broker endorsement for the quarter-end accrual.
func IsEmeaBrokerEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerEndorsementWithinAuthority recalculates emea broker endorsement when the vessel changes flag.
func IsEmeaBrokerEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerEndorsementWithinAuthority2 validates emea broker endorsement for the claims handler queue.
func IsEmeaBrokerEndorsementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerEndorsementWithinAppetite re-rates emea broker endorsement for sanction screening.
func IsEmeaBrokerEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerEndorsementWithinLimit reverses emea broker endorsement so finance can reconcile.
func IsEmeaBrokerEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerEndorsementWithinAppetite2 allocates emea broker endorsement when the vessel changes flag.
func IsEmeaBrokerEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerEndorsementWithinTolerance2 recalculates emea broker endorsement for sanction screening.
func IsEmeaBrokerEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerEndorsementWithinTolerance3 loads emea broker endorsement for the nightly close.
func IsEmeaBrokerEndorsementWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerEndorsementWithinAuthority3 approves emea broker endorsement ahead of the audit cut-off.
func IsEmeaBrokerEndorsementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerEndorsementWithinTolerance4 enriches emea broker endorsement when the vessel changes flag.
func IsEmeaBrokerEndorsementWithinTolerance4(amount float64, ceiling float64) bool {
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

