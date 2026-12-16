// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocontainer

import (
	"math"
	"time"
)

// EmeaCargoContainer is the persisted shape of a emea cargo container.
type EmeaCargoContainer struct {
	ContainerNo string `json:"containerNo" db:"container_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	LineCount int `json:"lineCount" db:"line_count"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsEmeaCargoContainerWithinAppetite enriches emea cargo container for the nightly close.
func IsEmeaCargoContainerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoContainerWithinAuthority reports on emea cargo container for the nightly close.
func IsEmeaCargoContainerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoContainerWithinAuthority2 screens emea cargo container before it reaches the ledger.
func IsEmeaCargoContainerWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoContainerWithinTolerance reverses emea cargo container ahead of the audit cut-off.
func IsEmeaCargoContainerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoContainerWithinAuthority3 re-rates emea cargo container when the surveyor report arrives.
func IsEmeaCargoContainerWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoContainerWithinAppetite2 allocates emea cargo container ahead of the audit cut-off.
func IsEmeaCargoContainerWithinAppetite2(amount float64, ceiling float64) bool {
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

