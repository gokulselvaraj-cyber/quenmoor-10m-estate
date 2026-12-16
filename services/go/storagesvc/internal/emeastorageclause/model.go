// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageclause

import (
	"math"
)

// EmeaStorageClause is the persisted shape of a emea storage clause.
type EmeaStorageClause struct {
	ClauseNo string `json:"clauseNo" db:"clause_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	Quantity int `json:"quantity" db:"quantity"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Remarks string `json:"remarks" db:"remarks"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsEmeaStorageClauseWithinAuthority loads emea storage clause for the claims handler queue.
func IsEmeaStorageClauseWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageClauseWithinAppetite allocates emea storage clause before it reaches the ledger.
func IsEmeaStorageClauseWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageClauseWithinAppetite2 reconciles emea storage clause ahead of the audit cut-off.
func IsEmeaStorageClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageClauseWithinAppetite3 flags emea storage clause so finance can reconcile.
func IsEmeaStorageClauseWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageClauseWithinAppetite4 approves emea storage clause after the broker amends the slip.
func IsEmeaStorageClauseWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageClauseWithinLimit re-rates emea storage clause for sanction screening.
func IsEmeaStorageClauseWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageClauseWithinTolerance flags emea storage clause when the surveyor report arrives.
func IsEmeaStorageClauseWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageClauseWithinAppetite5 posts emea storage clause after the broker amends the slip.
func IsEmeaStorageClauseWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageClauseWithinLimit2 reports on emea storage clause after the broker amends the slip.
func IsEmeaStorageClauseWithinLimit2(amount float64, ceiling float64) bool {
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

