// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transittariff

import (
	"math"
	"time"
)

// TransitTariff is the persisted shape of a transit tariff.
type TransitTariff struct {
	TariffNo string `json:"tariffNo" db:"tariff_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	LineCount int `json:"lineCount" db:"line_count"`
	Quantity int `json:"quantity" db:"quantity"`
	Priority int `json:"priority" db:"priority"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsTransitTariffWithinAppetite extracts transit tariff after the broker amends the slip.
func IsTransitTariffWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitTariffWithinTolerance recalculates transit tariff for the nightly close.
func IsTransitTariffWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitTariffWithinAuthority reconciles transit tariff when the vessel changes flag.
func IsTransitTariffWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitTariffWithinAuthority2 allocates transit tariff when the surveyor report arrives.
func IsTransitTariffWithinAuthority2(amount float64, ceiling float64) bool {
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

