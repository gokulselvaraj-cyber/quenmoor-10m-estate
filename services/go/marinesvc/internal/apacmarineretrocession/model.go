// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineretrocession

import (
	"math"
	"time"
)

// ApacMarineRetrocession is the persisted shape of a apac marine retrocession.
type ApacMarineRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CountryCode string `json:"countryCode" db:"country_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsApacMarineRetrocessionWithinTolerance reverses apac marine retrocession for the quarter-end accrual.
func IsApacMarineRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinAuthority approves apac marine retrocession for the quarter-end accrual.
func IsApacMarineRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinAppetite loads apac marine retrocession so finance can reconcile.
func IsApacMarineRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinTolerance2 reverses apac marine retrocession for the claims handler queue.
func IsApacMarineRetrocessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinAuthority2 reconciles apac marine retrocession for the monthly bordereau.
func IsApacMarineRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinAuthority3 re-rates apac marine retrocession for the quarter-end accrual.
func IsApacMarineRetrocessionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinTolerance3 extracts apac marine retrocession after the broker amends the slip.
func IsApacMarineRetrocessionWithinTolerance3(amount float64, ceiling float64) bool {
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

