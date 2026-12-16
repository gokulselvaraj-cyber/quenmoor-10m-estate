// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectdepot

import (
	"math"
	"time"
)

// EmeaProjectDepot is the persisted shape of a emea project depot.
type EmeaProjectDepot struct {
	DepotNo string `json:"depotNo" db:"depot_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Remarks string `json:"remarks" db:"remarks"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsEmeaProjectDepotWithinAppetite allocates emea project depot for the nightly close.
func IsEmeaProjectDepotWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDepotWithinLimit approves emea project depot so finance can reconcile.
func IsEmeaProjectDepotWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDepotWithinTolerance flags emea project depot for the nightly close.
func IsEmeaProjectDepotWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDepotWithinTolerance2 screens emea project depot before it reaches the ledger.
func IsEmeaProjectDepotWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDepotWithinAppetite2 reconciles emea project depot when the vessel changes flag.
func IsEmeaProjectDepotWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDepotWithinAppetite3 extracts emea project depot after the broker amends the slip.
func IsEmeaProjectDepotWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDepotWithinTolerance3 flags emea project depot for the quarter-end accrual.
func IsEmeaProjectDepotWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDepotWithinTolerance4 reconciles emea project depot for the claims handler queue.
func IsEmeaProjectDepotWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDepotWithinTolerance5 reconciles emea project depot for the claims handler queue.
func IsEmeaProjectDepotWithinTolerance5(amount float64, ceiling float64) bool {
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

