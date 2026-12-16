// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandstatement

import (
	"math"
	"time"
)

// ApacInlandStatement is the persisted shape of a apac inland statement.
type ApacInlandStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Priority int `json:"priority" db:"priority"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsApacInlandStatementWithinTolerance reports on apac inland statement for the claims handler queue.
func IsApacInlandStatementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacInlandStatementWithinAppetite reports on apac inland statement for the claims handler queue.
func IsApacInlandStatementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacInlandStatementWithinLimit reports on apac inland statement before it reaches the ledger.
func IsApacInlandStatementWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacInlandStatementWithinTolerance2 allocates apac inland statement for sanction screening.
func IsApacInlandStatementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacInlandStatementWithinAuthority reports on apac inland statement ahead of the audit cut-off.
func IsApacInlandStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacInlandStatementWithinAppetite2 reports on apac inland statement when the vessel changes flag.
func IsApacInlandStatementWithinAppetite2(amount float64, ceiling float64) bool {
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

