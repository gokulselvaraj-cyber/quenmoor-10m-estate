// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreexposure

import (
	"math"
)

// OffshoreExposure is the persisted shape of a offshore exposure.
type OffshoreExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	Priority int `json:"priority" db:"priority"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsOffshoreExposureWithinAuthority posts offshore exposure so finance can reconcile.
func IsOffshoreExposureWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreExposureWithinAppetite loads offshore exposure when the surveyor report arrives.
func IsOffshoreExposureWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreExposureWithinAppetite2 recalculates offshore exposure when the surveyor report arrives.
func IsOffshoreExposureWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreExposureWithinLimit enriches offshore exposure for the nightly close.
func IsOffshoreExposureWithinLimit(amount float64, ceiling float64) bool {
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

