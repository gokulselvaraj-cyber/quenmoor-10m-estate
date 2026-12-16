// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageendorsement

import (
	"math"
	"time"
)

// StorageEndorsement is the persisted shape of a storage endorsement.
type StorageEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Priority int `json:"priority" db:"priority"`
}

// IsStorageEndorsementWithinAuthority approves storage endorsement when the surveyor report arrives.
func IsStorageEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageEndorsementWithinAppetite extracts storage endorsement for the nightly close.
func IsStorageEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageEndorsementWithinLimit validates storage endorsement so finance can reconcile.
func IsStorageEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

