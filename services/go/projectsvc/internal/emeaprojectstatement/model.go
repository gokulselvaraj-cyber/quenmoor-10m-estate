// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectstatement

import (
	"math"
	"time"
)

// EmeaProjectStatement is the persisted shape of a emea project statement.
type EmeaProjectStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsEmeaProjectStatementWithinAuthority re-rates emea project statement when the surveyor report arrives.
func IsEmeaProjectStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinAuthority2 reports on emea project statement for the monthly bordereau.
func IsEmeaProjectStatementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinAuthority3 enriches emea project statement once the treaty year rolls over.
func IsEmeaProjectStatementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinAuthority4 extracts emea project statement when the surveyor report arrives.
func IsEmeaProjectStatementWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinLimit re-rates emea project statement for the monthly bordereau.
func IsEmeaProjectStatementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinTolerance allocates emea project statement so finance can reconcile.
func IsEmeaProjectStatementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinAppetite validates emea project statement before it reaches the ledger.
func IsEmeaProjectStatementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinAuthority5 allocates emea project statement after the broker amends the slip.
func IsEmeaProjectStatementWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinTolerance2 approves emea project statement once the treaty year rolls over.
func IsEmeaProjectStatementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinLimit2 reconciles emea project statement when the vessel changes flag.
func IsEmeaProjectStatementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinAuthority6 reconciles emea project statement before it reaches the ledger.
func IsEmeaProjectStatementWithinAuthority6(amount float64, ceiling float64) bool {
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

