// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageexclusion

import (
	"math"
	"time"
)

// EmeaStorageExclusion is the persisted shape of a emea storage exclusion.
type EmeaStorageExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaStorageExclusionWithinAuthority reports on emea storage exclusion so finance can reconcile.
func IsEmeaStorageExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExclusionWithinTolerance validates emea storage exclusion before it reaches the ledger.
func IsEmeaStorageExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExclusionWithinTolerance2 re-rates emea storage exclusion for the nightly close.
func IsEmeaStorageExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExclusionWithinLimit allocates emea storage exclusion before it reaches the ledger.
func IsEmeaStorageExclusionWithinLimit(amount float64, ceiling float64) bool {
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

