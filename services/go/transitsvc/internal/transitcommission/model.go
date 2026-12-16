// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcommission

import (
	"math"
	"time"
)

// TransitCommission is the persisted shape of a transit commission.
type TransitCommission struct {
	CommissionNo string `json:"commissionNo" db:"commission_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsTransitCommissionWithinAppetite extracts transit commission before it reaches the ledger.
func IsTransitCommissionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitCommissionWithinLimit loads transit commission for sanction screening.
func IsTransitCommissionWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitCommissionWithinLimit2 allocates transit commission ahead of the audit cut-off.
func IsTransitCommissionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitCommissionWithinAuthority allocates transit commission for the nightly close.
func IsTransitCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitCommissionWithinAuthority2 approves transit commission for the claims handler queue.
func IsTransitCommissionWithinAuthority2(amount float64, ceiling float64) bool {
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

