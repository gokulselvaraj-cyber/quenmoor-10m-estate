// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandbordereau

import (
	"math"
	"time"
)

// EmeaInlandBordereau is the persisted shape of a emea inland bordereau.
type EmeaInlandBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaInlandBordereauWithinAuthority archives emea inland bordereau ahead of the audit cut-off.
func IsEmeaInlandBordereauWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandBordereauWithinLimit reports on emea inland bordereau once the treaty year rolls over.
func IsEmeaInlandBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandBordereauWithinTolerance posts emea inland bordereau ahead of the audit cut-off.
func IsEmeaInlandBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandBordereauWithinAppetite recalculates emea inland bordereau for sanction screening.
func IsEmeaInlandBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandBordereauWithinAppetite2 approves emea inland bordereau before it reaches the ledger.
func IsEmeaInlandBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

