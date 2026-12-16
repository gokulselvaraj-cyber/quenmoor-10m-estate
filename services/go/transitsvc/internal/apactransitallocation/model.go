// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitallocation

import (
	"math"
)

// ApacTransitAllocation is the persisted shape of a apac transit allocation.
type ApacTransitAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Priority int `json:"priority" db:"priority"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsApacTransitAllocationWithinAuthority reverses apac transit allocation for the monthly bordereau.
func IsApacTransitAllocationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacTransitAllocationWithinLimit approves apac transit allocation so finance can reconcile.
func IsApacTransitAllocationWithinLimit(amount float64, ceiling float64) bool {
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

