// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargohold

import (
	"math"
	"time"
)

// EmeaCargoHold is the persisted shape of a emea cargo hold.
type EmeaCargoHold struct {
	HoldNo string `json:"holdNo" db:"hold_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsEmeaCargoHoldWithinLimit reverses emea cargo hold before it reaches the ledger.
func IsEmeaCargoHoldWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoHoldWithinAuthority reconciles emea cargo hold for the monthly bordereau.
func IsEmeaCargoHoldWithinAuthority(amount float64, ceiling float64) bool {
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

