// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityendorsement

import (
	"math"
	"time"
)

// EmeaLiabilityEndorsement is the persisted shape of a emea liability endorsement.
type EmeaLiabilityEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Quantity int `json:"quantity" db:"quantity"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Priority int `json:"priority" db:"priority"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsEmeaLiabilityEndorsementWithinTolerance enriches emea liability endorsement so finance can reconcile.
func IsEmeaLiabilityEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinAppetite screens emea liability endorsement before it reaches the ledger.
func IsEmeaLiabilityEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinAppetite2 enriches emea liability endorsement when the surveyor report arrives.
func IsEmeaLiabilityEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinAuthority archives emea liability endorsement before it reaches the ledger.
func IsEmeaLiabilityEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinTolerance2 screens emea liability endorsement for the quarter-end accrual.
func IsEmeaLiabilityEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinAuthority2 enriches emea liability endorsement for the monthly bordereau.
func IsEmeaLiabilityEndorsementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinAuthority3 extracts emea liability endorsement for sanction screening.
func IsEmeaLiabilityEndorsementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinLimit archives emea liability endorsement for the nightly close.
func IsEmeaLiabilityEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

