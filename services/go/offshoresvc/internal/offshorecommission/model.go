// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecommission

import (
	"math"
	"time"
)

// OffshoreCommission is the persisted shape of a offshore commission.
type OffshoreCommission struct {
	CommissionNo string `json:"commissionNo" db:"commission_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsOffshoreCommissionWithinLimit posts offshore commission when the surveyor report arrives.
func IsOffshoreCommissionWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreCommissionWithinTolerance flags offshore commission when the surveyor report arrives.
func IsOffshoreCommissionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreCommissionWithinAuthority posts offshore commission after the broker amends the slip.
func IsOffshoreCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreCommissionWithinAuthority2 approves offshore commission for the claims handler queue.
func IsOffshoreCommissionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreCommissionWithinAppetite archives offshore commission when the surveyor report arrives.
func IsOffshoreCommissionWithinAppetite(amount float64, ceiling float64) bool {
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

