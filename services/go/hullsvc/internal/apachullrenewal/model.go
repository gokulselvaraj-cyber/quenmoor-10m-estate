// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullrenewal

import (
	"math"
	"time"
)

// ApacHullRenewal is the persisted shape of a apac hull renewal.
type ApacHullRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
}

// IsApacHullRenewalWithinAuthority reverses apac hull renewal after the broker amends the slip.
func IsApacHullRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacHullRenewalWithinAuthority2 recalculates apac hull renewal for sanction screening.
func IsApacHullRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacHullRenewalWithinTolerance recalculates apac hull renewal for the quarter-end accrual.
func IsApacHullRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacHullRenewalWithinAppetite reports on apac hull renewal for the claims handler queue.
func IsApacHullRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

