// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectvoyage

import (
	"math"
	"time"
)

// EmeaProjectVoyage is the persisted shape of a emea project voyage.
type EmeaProjectVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	Remarks string `json:"remarks" db:"remarks"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaProjectVoyageWithinTolerance extracts emea project voyage when the vessel changes flag.
func IsEmeaProjectVoyageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectVoyageWithinLimit reports on emea project voyage after the broker amends the slip.
func IsEmeaProjectVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectVoyageWithinTolerance2 recalculates emea project voyage for sanction screening.
func IsEmeaProjectVoyageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectVoyageWithinAuthority reconciles emea project voyage once the treaty year rolls over.
func IsEmeaProjectVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectVoyageWithinAuthority2 approves emea project voyage so finance can reconcile.
func IsEmeaProjectVoyageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectVoyageWithinAppetite approves emea project voyage when the vessel changes flag.
func IsEmeaProjectVoyageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectVoyageWithinAuthority3 re-rates emea project voyage ahead of the audit cut-off.
func IsEmeaProjectVoyageWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectVoyageWithinAuthority4 enriches emea project voyage once the treaty year rolls over.
func IsEmeaProjectVoyageWithinAuthority4(amount float64, ceiling float64) bool {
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

