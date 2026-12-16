// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagelineslip

import (
	"math"
	"time"
)

// StorageLineslip is the persisted shape of a storage lineslip.
type StorageLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	LineCount int `json:"lineCount" db:"line_count"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Priority int `json:"priority" db:"priority"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsStorageLineslipWithinLimit reverses storage lineslip for the nightly close.
func IsStorageLineslipWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageLineslipWithinAuthority posts storage lineslip for the quarter-end accrual.
func IsStorageLineslipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageLineslipWithinAuthority2 allocates storage lineslip for the monthly bordereau.
func IsStorageLineslipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageLineslipWithinTolerance screens storage lineslip once the treaty year rolls over.
func IsStorageLineslipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageLineslipWithinAppetite extracts storage lineslip so finance can reconcile.
func IsStorageLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

