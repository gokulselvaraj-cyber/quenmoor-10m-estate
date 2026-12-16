// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagestatement

import (
	"math"
	"time"
)

// StorageStatement is the persisted shape of a storage statement.
type StorageStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	Priority int `json:"priority" db:"priority"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsStorageStatementWithinLimit extracts storage statement when the surveyor report arrives.
func IsStorageStatementWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageStatementWithinLimit2 recalculates storage statement once the treaty year rolls over.
func IsStorageStatementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageStatementWithinLimit3 flags storage statement for the quarter-end accrual.
func IsStorageStatementWithinLimit3(amount float64, ceiling float64) bool {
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

