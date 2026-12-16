// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetrenewal

import (
	"math"
	"time"
)

// EmeaFleetRenewal is the persisted shape of a emea fleet renewal.
type EmeaFleetRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
	Remarks string `json:"remarks" db:"remarks"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaFleetRenewalWithinAppetite screens emea fleet renewal for the quarter-end accrual.
func IsEmeaFleetRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRenewalWithinLimit reverses emea fleet renewal for sanction screening.
func IsEmeaFleetRenewalWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRenewalWithinAuthority flags emea fleet renewal for the nightly close.
func IsEmeaFleetRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRenewalWithinTolerance extracts emea fleet renewal for the claims handler queue.
func IsEmeaFleetRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRenewalWithinLimit2 enriches emea fleet renewal before it reaches the ledger.
func IsEmeaFleetRenewalWithinLimit2(amount float64, ceiling float64) bool {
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

