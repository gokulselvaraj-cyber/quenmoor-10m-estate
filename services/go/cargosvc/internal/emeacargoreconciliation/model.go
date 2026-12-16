// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoreconciliation

import (
	"math"
	"time"
)

// EmeaCargoReconciliation is the persisted shape of a emea cargo reconciliation.
type EmeaCargoReconciliation struct {
	ReconciliationNo string `json:"reconciliationNo" db:"reconciliation_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Priority int `json:"priority" db:"priority"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	LineCount int `json:"lineCount" db:"line_count"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsEmeaCargoReconciliationWithinLimit enriches emea cargo reconciliation when the surveyor report arrives.
func IsEmeaCargoReconciliationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoReconciliationWithinAuthority recalculates emea cargo reconciliation so finance can reconcile.
func IsEmeaCargoReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoReconciliationWithinAppetite enriches emea cargo reconciliation when the vessel changes flag.
func IsEmeaCargoReconciliationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoReconciliationWithinAppetite2 validates emea cargo reconciliation for sanction screening.
func IsEmeaCargoReconciliationWithinAppetite2(amount float64, ceiling float64) bool {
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

