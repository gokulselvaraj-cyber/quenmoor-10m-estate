// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoadjuster

import (
	"math"
	"time"
)

// EmeaCargoAdjuster is the persisted shape of a emea cargo adjuster.
type EmeaCargoAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
}

// IsEmeaCargoAdjusterWithinAppetite allocates emea cargo adjuster for sanction screening.
func IsEmeaCargoAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAdjusterWithinAuthority flags emea cargo adjuster so finance can reconcile.
func IsEmeaCargoAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAdjusterWithinTolerance enriches emea cargo adjuster for the nightly close.
func IsEmeaCargoAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

