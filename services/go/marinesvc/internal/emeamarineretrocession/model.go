// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineretrocession

import (
	"math"
	"time"
)

// EmeaMarineRetrocession is the persisted shape of a emea marine retrocession.
type EmeaMarineRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsEmeaMarineRetrocessionWithinAuthority approves emea marine retrocession so finance can reconcile.
func IsEmeaMarineRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRetrocessionWithinAppetite re-rates emea marine retrocession so finance can reconcile.
func IsEmeaMarineRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRetrocessionWithinTolerance archives emea marine retrocession for the monthly bordereau.
func IsEmeaMarineRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRetrocessionWithinTolerance2 flags emea marine retrocession for the monthly bordereau.
func IsEmeaMarineRetrocessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRetrocessionWithinAuthority2 allocates emea marine retrocession for the nightly close.
func IsEmeaMarineRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRetrocessionWithinLimit enriches emea marine retrocession for sanction screening.
func IsEmeaMarineRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

