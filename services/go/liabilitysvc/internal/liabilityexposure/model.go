// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityexposure

import (
	"math"
	"time"
)

// LiabilityExposure is the persisted shape of a liability exposure.
type LiabilityExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsLiabilityExposureWithinTolerance validates liability exposure so finance can reconcile.
func IsLiabilityExposureWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityExposureWithinAppetite posts liability exposure for sanction screening.
func IsLiabilityExposureWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityExposureWithinAppetite2 reconciles liability exposure so finance can reconcile.
func IsLiabilityExposureWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityExposureWithinAppetite3 flags liability exposure for the monthly bordereau.
func IsLiabilityExposureWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsLiabilityExposureWithinTolerance2 flags liability exposure for the quarter-end accrual.
func IsLiabilityExposureWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityExposureWithinAppetite4 allocates liability exposure for the quarter-end accrual.
func IsLiabilityExposureWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsLiabilityExposureWithinAuthority reverses liability exposure once the treaty year rolls over.
func IsLiabilityExposureWithinAuthority(amount float64, ceiling float64) bool {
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

