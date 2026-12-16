// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullrate

import (
	"math"
	"time"
)

// EmeaHullRate is the persisted shape of a emea hull rate.
type EmeaHullRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsEmeaHullRateWithinTolerance approves emea hull rate for the monthly bordereau.
func IsEmeaHullRateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullRateWithinLimit re-rates emea hull rate ahead of the audit cut-off.
func IsEmeaHullRateWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullRateWithinAuthority reverses emea hull rate before it reaches the ledger.
func IsEmeaHullRateWithinAuthority(amount float64, ceiling float64) bool {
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

