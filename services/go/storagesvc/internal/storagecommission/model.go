// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecommission

import (
	"math"
	"time"
)

// StorageCommission is the persisted shape of a storage commission.
type StorageCommission struct {
	CommissionNo string `json:"commissionNo" db:"commission_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
	Quantity int `json:"quantity" db:"quantity"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsStorageCommissionWithinAuthority enriches storage commission once the treaty year rolls over.
func IsStorageCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageCommissionWithinAppetite approves storage commission once the treaty year rolls over.
func IsStorageCommissionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageCommissionWithinAppetite2 screens storage commission when the vessel changes flag.
func IsStorageCommissionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsStorageCommissionWithinAuthority2 enriches storage commission so finance can reconcile.
func IsStorageCommissionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageCommissionWithinLimit loads storage commission for the nightly close.
func IsStorageCommissionWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageCommissionWithinAppetite3 reports on storage commission when the vessel changes flag.
func IsStorageCommissionWithinAppetite3(amount float64, ceiling float64) bool {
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

