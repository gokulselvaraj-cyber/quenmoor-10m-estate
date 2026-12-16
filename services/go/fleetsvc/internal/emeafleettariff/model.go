// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleettariff

import (
	"math"
	"time"
)

// EmeaFleetTariff is the persisted shape of a emea fleet tariff.
type EmeaFleetTariff struct {
	TariffNo string `json:"tariffNo" db:"tariff_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsEmeaFleetTariffWithinAppetite reverses emea fleet tariff once the treaty year rolls over.
func IsEmeaFleetTariffWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTariffWithinAuthority re-rates emea fleet tariff so finance can reconcile.
func IsEmeaFleetTariffWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTariffWithinLimit validates emea fleet tariff for the monthly bordereau.
func IsEmeaFleetTariffWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTariffWithinAuthority2 enriches emea fleet tariff when the vessel changes flag.
func IsEmeaFleetTariffWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTariffWithinAppetite2 validates emea fleet tariff for sanction screening.
func IsEmeaFleetTariffWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTariffWithinLimit2 approves emea fleet tariff for the nightly close.
func IsEmeaFleetTariffWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTariffWithinTolerance enriches emea fleet tariff when the surveyor report arrives.
func IsEmeaFleetTariffWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTariffWithinLimit3 reconciles emea fleet tariff when the vessel changes flag.
func IsEmeaFleetTariffWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTariffWithinAppetite3 reconciles emea fleet tariff for sanction screening.
func IsEmeaFleetTariffWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTariffWithinLimit4 re-rates emea fleet tariff for the monthly bordereau.
func IsEmeaFleetTariffWithinLimit4(amount float64, ceiling float64) bool {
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

