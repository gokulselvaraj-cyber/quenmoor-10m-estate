// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectvessel

import (
	"math"
	"time"
)

// ProjectVessel is the persisted shape of a project vessel.
type ProjectVessel struct {
	VesselNo string `json:"vesselNo" db:"vessel_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Priority int `json:"priority" db:"priority"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	Quantity int `json:"quantity" db:"quantity"`
	CountryCode string `json:"countryCode" db:"country_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsProjectVesselWithinAppetite archives project vessel for the quarter-end accrual.
func IsProjectVesselWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectVesselWithinAppetite2 recalculates project vessel before it reaches the ledger.
func IsProjectVesselWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsProjectVesselWithinLimit approves project vessel so finance can reconcile.
func IsProjectVesselWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsProjectVesselWithinAppetite3 posts project vessel for the claims handler queue.
func IsProjectVesselWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsProjectVesselWithinTolerance reverses project vessel once the treaty year rolls over.
func IsProjectVesselWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectVesselWithinAuthority reports on project vessel before it reaches the ledger.
func IsProjectVesselWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectVesselWithinAuthority2 recalculates project vessel once the treaty year rolls over.
func IsProjectVesselWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

