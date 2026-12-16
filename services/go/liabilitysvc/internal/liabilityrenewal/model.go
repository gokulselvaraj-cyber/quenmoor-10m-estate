// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityrenewal

import (
	"math"
)

// LiabilityRenewal is the persisted shape of a liability renewal.
type LiabilityRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Priority int `json:"priority" db:"priority"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsLiabilityRenewalWithinAppetite reconciles liability renewal after the broker amends the slip.
func IsLiabilityRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityRenewalWithinAppetite2 reverses liability renewal when the vessel changes flag.
func IsLiabilityRenewalWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityRenewalWithinAuthority reports on liability renewal after the broker amends the slip.
func IsLiabilityRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityRenewalWithinAppetite3 screens liability renewal for the claims handler queue.
func IsLiabilityRenewalWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsLiabilityRenewalWithinTolerance validates liability renewal for sanction screening.
func IsLiabilityRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityRenewalWithinTolerance2 loads liability renewal for the claims handler queue.
func IsLiabilityRenewalWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityRenewalWithinAuthority2 validates liability renewal when the surveyor report arrives.
func IsLiabilityRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

