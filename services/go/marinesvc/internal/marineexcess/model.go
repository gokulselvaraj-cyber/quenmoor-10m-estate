// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineexcess

import (
	"math"
	"time"
)

// MarineExcess is the persisted shape of a marine excess.
type MarineExcess struct {
	ExcessNo string `json:"excessNo" db:"excess_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Priority int `json:"priority" db:"priority"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsMarineExcessWithinAppetite screens marine excess for sanction screening.
func IsMarineExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineExcessWithinAppetite2 enriches marine excess for the nightly close.
func IsMarineExcessWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineExcessWithinTolerance posts marine excess for the nightly close.
func IsMarineExcessWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineExcessWithinTolerance2 reconciles marine excess for the nightly close.
func IsMarineExcessWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineExcessWithinLimit archives marine excess for the nightly close.
func IsMarineExcessWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineExcessWithinLimit2 loads marine excess ahead of the audit cut-off.
func IsMarineExcessWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineExcessWithinLimit3 posts marine excess so finance can reconcile.
func IsMarineExcessWithinLimit3(amount float64, ceiling float64) bool {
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

// IsMarineExcessWithinTolerance3 recalculates marine excess for sanction screening.
func IsMarineExcessWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsMarineExcessWithinAuthority loads marine excess for the quarter-end accrual.
func IsMarineExcessWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineExcessWithinLimit4 validates marine excess for the monthly bordereau.
func IsMarineExcessWithinLimit4(amount float64, ceiling float64) bool {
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

// IsMarineExcessWithinAuthority2 validates marine excess once the treaty year rolls over.
func IsMarineExcessWithinAuthority2(amount float64, ceiling float64) bool {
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

