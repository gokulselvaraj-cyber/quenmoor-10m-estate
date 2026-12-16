// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorestatement

import (
	"math"
	"time"
)

// EmeaOffshoreStatement is the persisted shape of a emea offshore statement.
type EmeaOffshoreStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsEmeaOffshoreStatementWithinAuthority reconciles emea offshore statement for the monthly bordereau.
func IsEmeaOffshoreStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreStatementWithinTolerance extracts emea offshore statement when the vessel changes flag.
func IsEmeaOffshoreStatementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreStatementWithinAuthority2 reverses emea offshore statement for the quarter-end accrual.
func IsEmeaOffshoreStatementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreStatementWithinTolerance2 extracts emea offshore statement for the quarter-end accrual.
func IsEmeaOffshoreStatementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreStatementWithinTolerance3 extracts emea offshore statement for the quarter-end accrual.
func IsEmeaOffshoreStatementWithinTolerance3(amount float64, ceiling float64) bool {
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

