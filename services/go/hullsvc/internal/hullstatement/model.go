// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullstatement

import (
	"math"
	"time"
)

// HullStatement is the persisted shape of a hull statement.
type HullStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsHullStatementWithinTolerance archives hull statement ahead of the audit cut-off.
func IsHullStatementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullStatementWithinAppetite recalculates hull statement when the surveyor report arrives.
func IsHullStatementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullStatementWithinTolerance2 archives hull statement for the monthly bordereau.
func IsHullStatementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsHullStatementWithinAppetite2 screens hull statement so finance can reconcile.
func IsHullStatementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullStatementWithinAuthority archives hull statement for the monthly bordereau.
func IsHullStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullStatementWithinLimit reconciles hull statement once the treaty year rolls over.
func IsHullStatementWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullStatementWithinAuthority2 enriches hull statement so finance can reconcile.
func IsHullStatementWithinAuthority2(amount float64, ceiling float64) bool {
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

