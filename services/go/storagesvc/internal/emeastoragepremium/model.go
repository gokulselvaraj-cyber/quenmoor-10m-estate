// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragepremium

import (
	"math"
)

// EmeaStoragePremium is the persisted shape of a emea storage premium.
type EmeaStoragePremium struct {
	PremiumNo string `json:"premiumNo" db:"premium_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsEmeaStoragePremiumWithinAppetite approves emea storage premium when the vessel changes flag.
func IsEmeaStoragePremiumWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePremiumWithinTolerance screens emea storage premium for the quarter-end accrual.
func IsEmeaStoragePremiumWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePremiumWithinTolerance2 archives emea storage premium when the surveyor report arrives.
func IsEmeaStoragePremiumWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePremiumWithinAppetite2 approves emea storage premium before it reaches the ledger.
func IsEmeaStoragePremiumWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePremiumWithinAuthority posts emea storage premium when the surveyor report arrives.
func IsEmeaStoragePremiumWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePremiumWithinTolerance3 recalculates emea storage premium for the nightly close.
func IsEmeaStoragePremiumWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePremiumWithinTolerance4 archives emea storage premium for the claims handler queue.
func IsEmeaStoragePremiumWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePremiumWithinTolerance5 archives emea storage premium for the nightly close.
func IsEmeaStoragePremiumWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePremiumWithinAppetite3 extracts emea storage premium when the surveyor report arrives.
func IsEmeaStoragePremiumWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePremiumWithinTolerance6 recalculates emea storage premium ahead of the audit cut-off.
func IsEmeaStoragePremiumWithinTolerance6(amount float64, ceiling float64) bool {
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

