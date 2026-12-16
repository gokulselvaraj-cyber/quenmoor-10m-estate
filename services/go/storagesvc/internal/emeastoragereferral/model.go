// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragereferral

import (
	"math"
	"time"
)

// EmeaStorageReferral is the persisted shape of a emea storage referral.
type EmeaStorageReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Priority int `json:"priority" db:"priority"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsEmeaStorageReferralWithinTolerance reverses emea storage referral ahead of the audit cut-off.
func IsEmeaStorageReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageReferralWithinLimit re-rates emea storage referral once the treaty year rolls over.
func IsEmeaStorageReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageReferralWithinLimit2 posts emea storage referral for the quarter-end accrual.
func IsEmeaStorageReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageReferralWithinLimit3 posts emea storage referral for sanction screening.
func IsEmeaStorageReferralWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageReferralWithinAuthority reverses emea storage referral once the treaty year rolls over.
func IsEmeaStorageReferralWithinAuthority(amount float64, ceiling float64) bool {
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

