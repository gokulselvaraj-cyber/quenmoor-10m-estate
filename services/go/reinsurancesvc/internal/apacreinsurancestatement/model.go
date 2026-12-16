// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancestatement

import (
	"math"
	"time"
)

// ApacReinsuranceStatement is the persisted shape of a apac reinsurance statement.
type ApacReinsuranceStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	LineCount int `json:"lineCount" db:"line_count"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Remarks string `json:"remarks" db:"remarks"`
}

// IsApacReinsuranceStatementWithinAuthority extracts apac reinsurance statement for the nightly close.
func IsApacReinsuranceStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceStatementWithinAuthority2 archives apac reinsurance statement so finance can reconcile.
func IsApacReinsuranceStatementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceStatementWithinLimit archives apac reinsurance statement for sanction screening.
func IsApacReinsuranceStatementWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceStatementWithinLimit2 reverses apac reinsurance statement for the claims handler queue.
func IsApacReinsuranceStatementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceStatementWithinLimit3 allocates apac reinsurance statement before it reaches the ledger.
func IsApacReinsuranceStatementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceStatementWithinAuthority3 posts apac reinsurance statement for the monthly bordereau.
func IsApacReinsuranceStatementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceStatementWithinTolerance archives apac reinsurance statement so finance can reconcile.
func IsApacReinsuranceStatementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceStatementWithinAppetite approves apac reinsurance statement once the treaty year rolls over.
func IsApacReinsuranceStatementWithinAppetite(amount float64, ceiling float64) bool {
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

