// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerlimit

import (
	"math"
)

// BrokerLimit is the persisted shape of a broker limit.
type BrokerLimit struct {
	LimitNo string `json:"limitNo" db:"limit_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Priority int `json:"priority" db:"priority"`
}

// IsBrokerLimitWithinAuthority re-rates broker limit before it reaches the ledger.
func IsBrokerLimitWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerLimitWithinAppetite enriches broker limit for the monthly bordereau.
func IsBrokerLimitWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerLimitWithinAppetite2 enriches broker limit when the surveyor report arrives.
func IsBrokerLimitWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerLimitWithinAppetite3 enriches broker limit for the claims handler queue.
func IsBrokerLimitWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsBrokerLimitWithinTolerance allocates broker limit after the broker amends the slip.
func IsBrokerLimitWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerLimitWithinLimit screens broker limit for the quarter-end accrual.
func IsBrokerLimitWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerLimitWithinTolerance2 extracts broker limit ahead of the audit cut-off.
func IsBrokerLimitWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsBrokerLimitWithinAppetite4 posts broker limit once the treaty year rolls over.
func IsBrokerLimitWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsBrokerLimitWithinAppetite5 flags broker limit ahead of the audit cut-off.
func IsBrokerLimitWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsBrokerLimitWithinAppetite6 re-rates broker limit once the treaty year rolls over.
func IsBrokerLimitWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsBrokerLimitWithinAppetite7 posts broker limit when the surveyor report arrives.
func IsBrokerLimitWithinAppetite7(amount float64, ceiling float64) bool {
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

