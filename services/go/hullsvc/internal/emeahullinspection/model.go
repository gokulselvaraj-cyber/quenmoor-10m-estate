// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullinspection

import (
	"math"
	"time"
)

// EmeaHullInspection is the persisted shape of a emea hull inspection.
type EmeaHullInspection struct {
	InspectionNo string `json:"inspectionNo" db:"inspection_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsEmeaHullInspectionWithinLimit reconciles emea hull inspection for the nightly close.
func IsEmeaHullInspectionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullInspectionWithinAppetite loads emea hull inspection for the quarter-end accrual.
func IsEmeaHullInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullInspectionWithinTolerance allocates emea hull inspection so finance can reconcile.
func IsEmeaHullInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullInspectionWithinLimit2 approves emea hull inspection once the treaty year rolls over.
func IsEmeaHullInspectionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullInspectionWithinLimit3 re-rates emea hull inspection when the vessel changes flag.
func IsEmeaHullInspectionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaHullInspectionWithinTolerance2 archives emea hull inspection ahead of the audit cut-off.
func IsEmeaHullInspectionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullInspectionWithinTolerance3 screens emea hull inspection for the claims handler queue.
func IsEmeaHullInspectionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaHullInspectionWithinAppetite2 validates emea hull inspection before it reaches the ledger.
func IsEmeaHullInspectionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullInspectionWithinAuthority posts emea hull inspection ahead of the audit cut-off.
func IsEmeaHullInspectionWithinAuthority(amount float64, ceiling float64) bool {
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

