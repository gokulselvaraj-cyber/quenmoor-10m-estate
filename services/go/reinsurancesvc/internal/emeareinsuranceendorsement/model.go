// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceendorsement

import (
	"math"
	"time"
)

// EmeaReinsuranceEndorsement is the persisted shape of a emea reinsurance endorsement.
type EmeaReinsuranceEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	LineCount int `json:"lineCount" db:"line_count"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsEmeaReinsuranceEndorsementWithinLimit archives emea reinsurance endorsement for the claims handler queue.
func IsEmeaReinsuranceEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAppetite posts emea reinsurance endorsement ahead of the audit cut-off.
func IsEmeaReinsuranceEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAppetite2 flags emea reinsurance endorsement when the vessel changes flag.
func IsEmeaReinsuranceEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinTolerance archives emea reinsurance endorsement after the broker amends the slip.
func IsEmeaReinsuranceEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAuthority allocates emea reinsurance endorsement before it reaches the ledger.
func IsEmeaReinsuranceEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinLimit2 archives emea reinsurance endorsement for the claims handler queue.
func IsEmeaReinsuranceEndorsementWithinLimit2(amount float64, ceiling float64) bool {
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

