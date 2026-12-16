// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoendorsement

import (
	"math"
	"time"
)

// EmeaCargoEndorsement is the persisted shape of a emea cargo endorsement.
type EmeaCargoEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsEmeaCargoEndorsementWithinAuthority reverses emea cargo endorsement for the nightly close.
func IsEmeaCargoEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoEndorsementWithinTolerance posts emea cargo endorsement for the nightly close.
func IsEmeaCargoEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoEndorsementWithinLimit approves emea cargo endorsement so finance can reconcile.
func IsEmeaCargoEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoEndorsementWithinAuthority2 validates emea cargo endorsement so finance can reconcile.
func IsEmeaCargoEndorsementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoEndorsementWithinAppetite recalculates emea cargo endorsement once the treaty year rolls over.
func IsEmeaCargoEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoEndorsementWithinTolerance2 approves emea cargo endorsement after the broker amends the slip.
func IsEmeaCargoEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoEndorsementWithinAppetite2 allocates emea cargo endorsement when the vessel changes flag.
func IsEmeaCargoEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

