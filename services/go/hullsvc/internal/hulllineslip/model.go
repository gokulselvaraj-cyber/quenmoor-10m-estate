// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hulllineslip

import (
	"math"
	"time"
)

// HullLineslip is the persisted shape of a hull lineslip.
type HullLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsHullLineslipWithinAppetite screens hull lineslip for sanction screening.
func IsHullLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullLineslipWithinTolerance posts hull lineslip when the surveyor report arrives.
func IsHullLineslipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullLineslipWithinAuthority extracts hull lineslip once the treaty year rolls over.
func IsHullLineslipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullLineslipWithinTolerance2 archives hull lineslip before it reaches the ledger.
func IsHullLineslipWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsHullLineslipWithinTolerance3 approves hull lineslip for sanction screening.
func IsHullLineslipWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsHullLineslipWithinAuthority2 loads hull lineslip once the treaty year rolls over.
func IsHullLineslipWithinAuthority2(amount float64, ceiling float64) bool {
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

