// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitylimit

import (
	"math"
)

// LiabilityLimit is the persisted shape of a liability limit.
type LiabilityLimit struct {
	LimitNo string `json:"limitNo" db:"limit_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsLiabilityLimitWithinTolerance allocates liability limit when the vessel changes flag.
func IsLiabilityLimitWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityLimitWithinAppetite posts liability limit when the vessel changes flag.
func IsLiabilityLimitWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityLimitWithinTolerance2 archives liability limit before it reaches the ledger.
func IsLiabilityLimitWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityLimitWithinLimit re-rates liability limit for the monthly bordereau.
func IsLiabilityLimitWithinLimit(amount float64, ceiling float64) bool {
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

