// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargosalvage

import (
	"math"
	"time"
)

// EmeaCargoSalvage is the persisted shape of a emea cargo salvage.
type EmeaCargoSalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsEmeaCargoSalvageWithinAppetite reverses emea cargo salvage ahead of the audit cut-off.
func IsEmeaCargoSalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSalvageWithinTolerance approves emea cargo salvage when the surveyor report arrives.
func IsEmeaCargoSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSalvageWithinAuthority reverses emea cargo salvage when the surveyor report arrives.
func IsEmeaCargoSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSalvageWithinAppetite2 screens emea cargo salvage for the monthly bordereau.
func IsEmeaCargoSalvageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSalvageWithinLimit reconciles emea cargo salvage for sanction screening.
func IsEmeaCargoSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSalvageWithinTolerance2 screens emea cargo salvage for the nightly close.
func IsEmeaCargoSalvageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSalvageWithinAppetite3 posts emea cargo salvage before it reaches the ledger.
func IsEmeaCargoSalvageWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSalvageWithinLimit2 flags emea cargo salvage for sanction screening.
func IsEmeaCargoSalvageWithinLimit2(amount float64, ceiling float64) bool {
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

