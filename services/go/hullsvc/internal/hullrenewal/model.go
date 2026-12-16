// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullrenewal

import (
	"math"
	"time"
)

// HullRenewal is the persisted shape of a hull renewal.
type HullRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	Priority int `json:"priority" db:"priority"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsHullRenewalWithinTolerance posts hull renewal when the surveyor report arrives.
func IsHullRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullRenewalWithinAuthority approves hull renewal when the surveyor report arrives.
func IsHullRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullRenewalWithinTolerance2 posts hull renewal for the quarter-end accrual.
func IsHullRenewalWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsHullRenewalWithinAppetite screens hull renewal for the nightly close.
func IsHullRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullRenewalWithinAppetite2 enriches hull renewal after the broker amends the slip.
func IsHullRenewalWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullRenewalWithinLimit enriches hull renewal for the claims handler queue.
func IsHullRenewalWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullRenewalWithinAppetite3 screens hull renewal for sanction screening.
func IsHullRenewalWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsHullRenewalWithinAuthority2 validates hull renewal before it reaches the ledger.
func IsHullRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsHullRenewalWithinTolerance3 extracts hull renewal for the quarter-end accrual.
func IsHullRenewalWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsHullRenewalWithinLimit2 reports on hull renewal for the nightly close.
func IsHullRenewalWithinLimit2(amount float64, ceiling float64) bool {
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

