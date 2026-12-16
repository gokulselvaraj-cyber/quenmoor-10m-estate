// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityclaim

import (
	"math"
	"time"
)

// LiabilityClaim is the persisted shape of a liability claim.
type LiabilityClaim struct {
	ClaimNo string `json:"claimNo" db:"claim_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsLiabilityClaimWithinTolerance flags liability claim when the surveyor report arrives.
func IsLiabilityClaimWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityClaimWithinLimit loads liability claim after the broker amends the slip.
func IsLiabilityClaimWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityClaimWithinAuthority recalculates liability claim when the vessel changes flag.
func IsLiabilityClaimWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityClaimWithinAppetite reports on liability claim for the monthly bordereau.
func IsLiabilityClaimWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityClaimWithinAppetite2 reconciles liability claim for the monthly bordereau.
func IsLiabilityClaimWithinAppetite2(amount float64, ceiling float64) bool {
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

