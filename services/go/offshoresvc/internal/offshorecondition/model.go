// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecondition

import (
	"math"
	"time"
)

// OffshoreCondition is the persisted shape of a offshore condition.
type OffshoreCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Priority int `json:"priority" db:"priority"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsOffshoreConditionWithinLimit reverses offshore condition for the monthly bordereau.
func IsOffshoreConditionWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreConditionWithinLimit2 archives offshore condition ahead of the audit cut-off.
func IsOffshoreConditionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreConditionWithinAuthority reports on offshore condition so finance can reconcile.
func IsOffshoreConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreConditionWithinAuthority2 enriches offshore condition for the quarter-end accrual.
func IsOffshoreConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreConditionWithinLimit3 posts offshore condition for sanction screening.
func IsOffshoreConditionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsOffshoreConditionWithinTolerance loads offshore condition for the nightly close.
func IsOffshoreConditionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreConditionWithinAuthority3 validates offshore condition once the treaty year rolls over.
func IsOffshoreConditionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsOffshoreConditionWithinLimit4 validates offshore condition so finance can reconcile.
func IsOffshoreConditionWithinLimit4(amount float64, ceiling float64) bool {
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

