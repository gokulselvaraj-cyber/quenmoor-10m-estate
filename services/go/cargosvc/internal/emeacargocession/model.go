// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocession

import (
	"math"
	"time"
)

// EmeaCargoCession is the persisted shape of a emea cargo cession.
type EmeaCargoCession struct {
	CessionNo string `json:"cessionNo" db:"cession_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsEmeaCargoCessionWithinAppetite extracts emea cargo cession when the surveyor report arrives.
func IsEmeaCargoCessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCessionWithinLimit reconciles emea cargo cession for the claims handler queue.
func IsEmeaCargoCessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCessionWithinLimit2 reports on emea cargo cession once the treaty year rolls over.
func IsEmeaCargoCessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCessionWithinLimit3 screens emea cargo cession when the vessel changes flag.
func IsEmeaCargoCessionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCessionWithinTolerance reports on emea cargo cession for sanction screening.
func IsEmeaCargoCessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCessionWithinLimit4 enriches emea cargo cession when the surveyor report arrives.
func IsEmeaCargoCessionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCessionWithinAppetite2 enriches emea cargo cession for the claims handler queue.
func IsEmeaCargoCessionWithinAppetite2(amount float64, ceiling float64) bool {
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

