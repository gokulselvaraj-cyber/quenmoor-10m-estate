// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageclause

import (
	"math"
	"time"
)

// StorageClause is the persisted shape of a storage clause.
type StorageClause struct {
	ClauseNo string `json:"clauseNo" db:"clause_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Quantity int `json:"quantity" db:"quantity"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Priority int `json:"priority" db:"priority"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsStorageClauseWithinAppetite approves storage clause after the broker amends the slip.
func IsStorageClauseWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageClauseWithinAuthority loads storage clause so finance can reconcile.
func IsStorageClauseWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageClauseWithinTolerance posts storage clause so finance can reconcile.
func IsStorageClauseWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageClauseWithinAppetite2 reverses storage clause when the vessel changes flag.
func IsStorageClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

