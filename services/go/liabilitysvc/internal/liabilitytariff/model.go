// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitytariff

import (
	"math"
	"time"
)

// LiabilityTariff is the persisted shape of a liability tariff.
type LiabilityTariff struct {
	TariffNo string `json:"tariffNo" db:"tariff_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsLiabilityTariffWithinAuthority screens liability tariff ahead of the audit cut-off.
func IsLiabilityTariffWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityTariffWithinAuthority2 archives liability tariff for the quarter-end accrual.
func IsLiabilityTariffWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilityTariffWithinAuthority3 archives liability tariff for sanction screening.
func IsLiabilityTariffWithinAuthority3(amount float64, ceiling float64) bool {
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

