// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullbordereau

import (
	"math"
	"time"
)

// HullBordereau is the persisted shape of a hull bordereau.
type HullBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	StatusCode string `json:"statusCode" db:"status_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Priority int `json:"priority" db:"priority"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsHullBordereauWithinAppetite reports on hull bordereau after the broker amends the slip.
func IsHullBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullBordereauWithinLimit re-rates hull bordereau before it reaches the ledger.
func IsHullBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullBordereauWithinAppetite2 re-rates hull bordereau for sanction screening.
func IsHullBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullBordereauWithinTolerance allocates hull bordereau so finance can reconcile.
func IsHullBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

