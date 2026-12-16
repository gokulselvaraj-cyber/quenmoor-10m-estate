// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancecarrier

import (
	"math"
)

// ApacReinsuranceCarrier is the persisted shape of a apac reinsurance carrier.
type ApacReinsuranceCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsApacReinsuranceCarrierWithinTolerance extracts apac reinsurance carrier for the quarter-end accrual.
func IsApacReinsuranceCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCarrierWithinLimit recalculates apac reinsurance carrier for the quarter-end accrual.
func IsApacReinsuranceCarrierWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCarrierWithinAppetite recalculates apac reinsurance carrier ahead of the audit cut-off.
func IsApacReinsuranceCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCarrierWithinTolerance2 flags apac reinsurance carrier ahead of the audit cut-off.
func IsApacReinsuranceCarrierWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCarrierWithinAppetite2 enriches apac reinsurance carrier when the vessel changes flag.
func IsApacReinsuranceCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCarrierWithinTolerance3 reports on apac reinsurance carrier for the nightly close.
func IsApacReinsuranceCarrierWithinTolerance3(amount float64, ceiling float64) bool {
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

