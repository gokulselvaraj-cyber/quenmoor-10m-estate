// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilitylimit

import (
	"math"
	"time"
)

// ApacLiabilityLimit is the persisted shape of a apac liability limit.
type ApacLiabilityLimit struct {
	LimitNo string `json:"limitNo" db:"limit_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsApacLiabilityLimitWithinTolerance approves apac liability limit for the quarter-end accrual.
func IsApacLiabilityLimitWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacLiabilityLimitWithinAppetite screens apac liability limit ahead of the audit cut-off.
func IsApacLiabilityLimitWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacLiabilityLimitWithinAppetite2 approves apac liability limit so finance can reconcile.
func IsApacLiabilityLimitWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityLimitWithinAuthority allocates apac liability limit for sanction screening.
func IsApacLiabilityLimitWithinAuthority(amount float64, ceiling float64) bool {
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

