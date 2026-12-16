// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetendorsement

import (
	"math"
	"time"
)

// ApacFleetEndorsement is the persisted shape of a apac fleet endorsement.
type ApacFleetEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsApacFleetEndorsementWithinAuthority enriches apac fleet endorsement once the treaty year rolls over.
func IsApacFleetEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacFleetEndorsementWithinAppetite reverses apac fleet endorsement for sanction screening.
func IsApacFleetEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacFleetEndorsementWithinAuthority2 enriches apac fleet endorsement for the quarter-end accrual.
func IsApacFleetEndorsementWithinAuthority2(amount float64, ceiling float64) bool {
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

