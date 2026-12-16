// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerinstalment

import (
	"math"
	"time"
)

// BrokerInstalment is the persisted shape of a broker instalment.
type BrokerInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsBrokerInstalmentWithinAuthority validates broker instalment for sanction screening.
func IsBrokerInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerInstalmentWithinAppetite archives broker instalment for the nightly close.
func IsBrokerInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerInstalmentWithinAppetite2 reports on broker instalment for sanction screening.
func IsBrokerInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerInstalmentWithinTolerance reconciles broker instalment for the nightly close.
func IsBrokerInstalmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerInstalmentWithinTolerance2 re-rates broker instalment for the monthly bordereau.
func IsBrokerInstalmentWithinTolerance2(amount float64, ceiling float64) bool {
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

