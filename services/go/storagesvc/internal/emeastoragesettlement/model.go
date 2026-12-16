// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragesettlement

import (
	"math"
)

// EmeaStorageSettlement is the persisted shape of a emea storage settlement.
type EmeaStorageSettlement struct {
	SettlementNo string `json:"settlementNo" db:"settlement_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaStorageSettlementWithinAuthority allocates emea storage settlement when the surveyor report arrives.
func IsEmeaStorageSettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSettlementWithinTolerance reconciles emea storage settlement when the vessel changes flag.
func IsEmeaStorageSettlementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSettlementWithinLimit enriches emea storage settlement so finance can reconcile.
func IsEmeaStorageSettlementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSettlementWithinTolerance2 screens emea storage settlement when the surveyor report arrives.
func IsEmeaStorageSettlementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSettlementWithinTolerance3 allocates emea storage settlement once the treaty year rolls over.
func IsEmeaStorageSettlementWithinTolerance3(amount float64, ceiling float64) bool {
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

