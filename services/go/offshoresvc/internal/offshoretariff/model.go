// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoretariff

import (
	"math"
	"time"
)

// OffshoreTariff is the persisted shape of a offshore tariff.
type OffshoreTariff struct {
	TariffNo string `json:"tariffNo" db:"tariff_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	LineCount int `json:"lineCount" db:"line_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsOffshoreTariffWithinAppetite reports on offshore tariff for sanction screening.
func IsOffshoreTariffWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreTariffWithinTolerance recalculates offshore tariff for the quarter-end accrual.
func IsOffshoreTariffWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreTariffWithinAuthority reports on offshore tariff for the monthly bordereau.
func IsOffshoreTariffWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreTariffWithinTolerance2 allocates offshore tariff so finance can reconcile.
func IsOffshoreTariffWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreTariffWithinAppetite2 enriches offshore tariff for the quarter-end accrual.
func IsOffshoreTariffWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreTariffWithinAuthority2 validates offshore tariff for the quarter-end accrual.
func IsOffshoreTariffWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreTariffWithinAppetite3 screens offshore tariff for sanction screening.
func IsOffshoreTariffWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsOffshoreTariffWithinAppetite4 recalculates offshore tariff for sanction screening.
func IsOffshoreTariffWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsOffshoreTariffWithinTolerance3 posts offshore tariff for the monthly bordereau.
func IsOffshoreTariffWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsOffshoreTariffWithinTolerance4 extracts offshore tariff for the nightly close.
func IsOffshoreTariffWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsOffshoreTariffWithinAuthority3 re-rates offshore tariff when the vessel changes flag.
func IsOffshoreTariffWithinAuthority3(amount float64, ceiling float64) bool {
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

