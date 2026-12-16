// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectwarranty

import (
	"math"
	"time"
)

// ProjectWarranty is the persisted shape of a project warranty.
type ProjectWarranty struct {
	WarrantyNo string `json:"warrantyNo" db:"warranty_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Priority int `json:"priority" db:"priority"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Quantity int `json:"quantity" db:"quantity"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsProjectWarrantyWithinTolerance screens project warranty before it reaches the ledger.
func IsProjectWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectWarrantyWithinTolerance2 validates project warranty after the broker amends the slip.
func IsProjectWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectWarrantyWithinAuthority archives project warranty for the nightly close.
func IsProjectWarrantyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectWarrantyWithinTolerance3 extracts project warranty for sanction screening.
func IsProjectWarrantyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsProjectWarrantyWithinTolerance4 allocates project warranty for the monthly bordereau.
func IsProjectWarrantyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsProjectWarrantyWithinAuthority2 recalculates project warranty once the treaty year rolls over.
func IsProjectWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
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

