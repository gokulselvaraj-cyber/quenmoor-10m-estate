// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageinstalment

import (
	"math"
	"time"
)

// EmeaStorageInstalment is the persisted shape of a emea storage instalment.
type EmeaStorageInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Priority int `json:"priority" db:"priority"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Quantity int `json:"quantity" db:"quantity"`
	CountryCode string `json:"countryCode" db:"country_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsEmeaStorageInstalmentWithinAppetite approves emea storage instalment so finance can reconcile.
func IsEmeaStorageInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInstalmentWithinTolerance flags emea storage instalment when the vessel changes flag.
func IsEmeaStorageInstalmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInstalmentWithinAppetite2 validates emea storage instalment when the vessel changes flag.
func IsEmeaStorageInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInstalmentWithinAuthority loads emea storage instalment for the monthly bordereau.
func IsEmeaStorageInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInstalmentWithinAuthority2 approves emea storage instalment when the vessel changes flag.
func IsEmeaStorageInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInstalmentWithinLimit loads emea storage instalment when the surveyor report arrives.
func IsEmeaStorageInstalmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInstalmentWithinTolerance2 loads emea storage instalment for the nightly close.
func IsEmeaStorageInstalmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInstalmentWithinTolerance3 screens emea storage instalment when the surveyor report arrives.
func IsEmeaStorageInstalmentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInstalmentWithinLimit2 screens emea storage instalment once the treaty year rolls over.
func IsEmeaStorageInstalmentWithinLimit2(amount float64, ceiling float64) bool {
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

