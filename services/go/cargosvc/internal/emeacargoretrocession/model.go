// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoretrocession

import (
	"math"
)

// EmeaCargoRetrocession is the persisted shape of a emea cargo retrocession.
type EmeaCargoRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsEmeaCargoRetrocessionWithinTolerance flags emea cargo retrocession when the vessel changes flag.
func IsEmeaCargoRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoRetrocessionWithinAppetite reconciles emea cargo retrocession for the quarter-end accrual.
func IsEmeaCargoRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoRetrocessionWithinAuthority recalculates emea cargo retrocession ahead of the audit cut-off.
func IsEmeaCargoRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoRetrocessionWithinAppetite2 allocates emea cargo retrocession for the claims handler queue.
func IsEmeaCargoRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

