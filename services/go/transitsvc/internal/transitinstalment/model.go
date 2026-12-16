// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitinstalment

import (
	"math"
	"time"
)

// TransitInstalment is the persisted shape of a transit instalment.
type TransitInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	LineCount int `json:"lineCount" db:"line_count"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	Priority int `json:"priority" db:"priority"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsTransitInstalmentWithinAuthority screens transit instalment for the quarter-end accrual.
func IsTransitInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitInstalmentWithinAuthority2 screens transit instalment for the monthly bordereau.
func IsTransitInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitInstalmentWithinAppetite reverses transit instalment so finance can reconcile.
func IsTransitInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitInstalmentWithinAuthority3 loads transit instalment for the quarter-end accrual.
func IsTransitInstalmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsTransitInstalmentWithinLimit screens transit instalment when the vessel changes flag.
func IsTransitInstalmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitInstalmentWithinLimit2 recalculates transit instalment after the broker amends the slip.
func IsTransitInstalmentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitInstalmentWithinTolerance screens transit instalment before it reaches the ledger.
func IsTransitInstalmentWithinTolerance(amount float64, ceiling float64) bool {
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

