// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecession

import (
	"math"
	"time"
)

// EmeaStorageCession is the persisted shape of a emea storage cession.
type EmeaStorageCession struct {
	CessionNo string `json:"cessionNo" db:"cession_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaStorageCessionWithinLimit reconciles emea storage cession when the vessel changes flag.
func IsEmeaStorageCessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCessionWithinLimit2 archives emea storage cession for sanction screening.
func IsEmeaStorageCessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCessionWithinAuthority reconciles emea storage cession for sanction screening.
func IsEmeaStorageCessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCessionWithinAuthority2 flags emea storage cession for the quarter-end accrual.
func IsEmeaStorageCessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCessionWithinTolerance approves emea storage cession for the quarter-end accrual.
func IsEmeaStorageCessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCessionWithinAuthority3 approves emea storage cession once the treaty year rolls over.
func IsEmeaStorageCessionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCessionWithinLimit3 allocates emea storage cession so finance can reconcile.
func IsEmeaStorageCessionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCessionWithinAppetite reconciles emea storage cession for the nightly close.
func IsEmeaStorageCessionWithinAppetite(amount float64, ceiling float64) bool {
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

