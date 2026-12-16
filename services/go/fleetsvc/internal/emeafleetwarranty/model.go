// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetwarranty

import (
	"math"
	"time"
)

// EmeaFleetWarranty is the persisted shape of a emea fleet warranty.
type EmeaFleetWarranty struct {
	WarrantyNo string `json:"warrantyNo" db:"warranty_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Remarks string `json:"remarks" db:"remarks"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsEmeaFleetWarrantyWithinAuthority archives emea fleet warranty for the claims handler queue.
func IsEmeaFleetWarrantyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetWarrantyWithinAppetite reverses emea fleet warranty after the broker amends the slip.
func IsEmeaFleetWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetWarrantyWithinAppetite2 posts emea fleet warranty before it reaches the ledger.
func IsEmeaFleetWarrantyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetWarrantyWithinTolerance validates emea fleet warranty ahead of the audit cut-off.
func IsEmeaFleetWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetWarrantyWithinAuthority2 loads emea fleet warranty for the claims handler queue.
func IsEmeaFleetWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetWarrantyWithinLimit enriches emea fleet warranty when the surveyor report arrives.
func IsEmeaFleetWarrantyWithinLimit(amount float64, ceiling float64) bool {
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

