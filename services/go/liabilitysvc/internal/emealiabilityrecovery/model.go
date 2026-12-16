// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityrecovery

import (
	"math"
	"time"
)

// EmeaLiabilityRecovery is the persisted shape of a emea liability recovery.
type EmeaLiabilityRecovery struct {
	RecoveryNo string `json:"recoveryNo" db:"recovery_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	Priority int `json:"priority" db:"priority"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaLiabilityRecoveryWithinTolerance enriches emea liability recovery for the quarter-end accrual.
func IsEmeaLiabilityRecoveryWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRecoveryWithinLimit archives emea liability recovery ahead of the audit cut-off.
func IsEmeaLiabilityRecoveryWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRecoveryWithinAuthority enriches emea liability recovery for the quarter-end accrual.
func IsEmeaLiabilityRecoveryWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRecoveryWithinLimit2 extracts emea liability recovery ahead of the audit cut-off.
func IsEmeaLiabilityRecoveryWithinLimit2(amount float64, ceiling float64) bool {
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

