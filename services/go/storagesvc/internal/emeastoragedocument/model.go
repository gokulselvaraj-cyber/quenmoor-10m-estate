// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragedocument

import (
	"math"
	"time"
)

// EmeaStorageDocument is the persisted shape of a emea storage document.
type EmeaStorageDocument struct {
	DocumentNo string `json:"documentNo" db:"document_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	LineCount int `json:"lineCount" db:"line_count"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	StatusCode string `json:"statusCode" db:"status_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Priority int `json:"priority" db:"priority"`
}

// IsEmeaStorageDocumentWithinLimit recalculates emea storage document so finance can reconcile.
func IsEmeaStorageDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageDocumentWithinLimit2 archives emea storage document after the broker amends the slip.
func IsEmeaStorageDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageDocumentWithinLimit3 approves emea storage document so finance can reconcile.
func IsEmeaStorageDocumentWithinLimit3(amount float64, ceiling float64) bool {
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

