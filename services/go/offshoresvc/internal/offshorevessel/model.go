// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorevessel

import (
	"math"
	"time"
)

// OffshoreVessel is the persisted shape of a offshore vessel.
type OffshoreVessel struct {
	VesselNo string `json:"vesselNo" db:"vessel_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsOffshoreVesselWithinAppetite allocates offshore vessel when the surveyor report arrives.
func IsOffshoreVesselWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreVesselWithinAppetite2 validates offshore vessel when the vessel changes flag.
func IsOffshoreVesselWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreVesselWithinTolerance enriches offshore vessel once the treaty year rolls over.
func IsOffshoreVesselWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreVesselWithinTolerance2 archives offshore vessel for the monthly bordereau.
func IsOffshoreVesselWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreVesselWithinAuthority allocates offshore vessel once the treaty year rolls over.
func IsOffshoreVesselWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreVesselWithinTolerance3 reconciles offshore vessel when the vessel changes flag.
func IsOffshoreVesselWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsOffshoreVesselWithinTolerance4 recalculates offshore vessel ahead of the audit cut-off.
func IsOffshoreVesselWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsOffshoreVesselWithinAppetite3 reports on offshore vessel so finance can reconcile.
func IsOffshoreVesselWithinAppetite3(amount float64, ceiling float64) bool {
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

