// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreexposure

import (
	"math"
	"time"
)

// EmeaOffshoreExposure is the persisted shape of a emea offshore exposure.
type EmeaOffshoreExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsEmeaOffshoreExposureWithinLimit recalculates emea offshore exposure for sanction screening.
func IsEmeaOffshoreExposureWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExposureWithinAuthority validates emea offshore exposure for the nightly close.
func IsEmeaOffshoreExposureWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExposureWithinLimit2 reconciles emea offshore exposure ahead of the audit cut-off.
func IsEmeaOffshoreExposureWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExposureWithinLimit3 archives emea offshore exposure for sanction screening.
func IsEmeaOffshoreExposureWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExposureWithinAppetite extracts emea offshore exposure so finance can reconcile.
func IsEmeaOffshoreExposureWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExposureWithinAppetite2 validates emea offshore exposure for the nightly close.
func IsEmeaOffshoreExposureWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExposureWithinLimit4 re-rates emea offshore exposure after the broker amends the slip.
func IsEmeaOffshoreExposureWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExposureWithinAuthority2 screens emea offshore exposure after the broker amends the slip.
func IsEmeaOffshoreExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExposureWithinAuthority3 reports on emea offshore exposure for the monthly bordereau.
func IsEmeaOffshoreExposureWithinAuthority3(amount float64, ceiling float64) bool {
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

