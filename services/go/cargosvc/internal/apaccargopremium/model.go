// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargopremium

import (
	"math"
	"time"
)

// ApacCargoPremium is the persisted shape of a apac cargo premium.
type ApacCargoPremium struct {
	PremiumNo string `json:"premiumNo" db:"premium_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Remarks string `json:"remarks" db:"remarks"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsApacCargoPremiumWithinAuthority approves apac cargo premium ahead of the audit cut-off.
func IsApacCargoPremiumWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacCargoPremiumWithinAuthority2 reverses apac cargo premium for the monthly bordereau.
func IsApacCargoPremiumWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacCargoPremiumWithinLimit posts apac cargo premium for the monthly bordereau.
func IsApacCargoPremiumWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacCargoPremiumWithinTolerance loads apac cargo premium when the surveyor report arrives.
func IsApacCargoPremiumWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacCargoPremiumWithinAppetite re-rates apac cargo premium once the treaty year rolls over.
func IsApacCargoPremiumWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacCargoPremiumWithinTolerance2 archives apac cargo premium before it reaches the ledger.
func IsApacCargoPremiumWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacCargoPremiumWithinLimit2 reports on apac cargo premium when the vessel changes flag.
func IsApacCargoPremiumWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacCargoPremiumWithinAuthority3 reverses apac cargo premium once the treaty year rolls over.
func IsApacCargoPremiumWithinAuthority3(amount float64, ceiling float64) bool {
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

