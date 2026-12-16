// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoresettlement

import (
	"math"
)

// EmeaOffshoreSettlement is the persisted shape of a emea offshore settlement.
type EmeaOffshoreSettlement struct {
	SettlementNo string `json:"settlementNo" db:"settlement_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Remarks string `json:"remarks" db:"remarks"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsEmeaOffshoreSettlementWithinAuthority screens emea offshore settlement for sanction screening.
func IsEmeaOffshoreSettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSettlementWithinAuthority2 reconciles emea offshore settlement once the treaty year rolls over.
func IsEmeaOffshoreSettlementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSettlementWithinLimit extracts emea offshore settlement for the claims handler queue.
func IsEmeaOffshoreSettlementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSettlementWithinLimit2 allocates emea offshore settlement for the quarter-end accrual.
func IsEmeaOffshoreSettlementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSettlementWithinAppetite approves emea offshore settlement for sanction screening.
func IsEmeaOffshoreSettlementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSettlementWithinTolerance screens emea offshore settlement for the claims handler queue.
func IsEmeaOffshoreSettlementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSettlementWithinTolerance2 extracts emea offshore settlement for sanction screening.
func IsEmeaOffshoreSettlementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSettlementWithinAuthority3 posts emea offshore settlement for the monthly bordereau.
func IsEmeaOffshoreSettlementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSettlementWithinTolerance3 posts emea offshore settlement for the quarter-end accrual.
func IsEmeaOffshoreSettlementWithinTolerance3(amount float64, ceiling float64) bool {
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

