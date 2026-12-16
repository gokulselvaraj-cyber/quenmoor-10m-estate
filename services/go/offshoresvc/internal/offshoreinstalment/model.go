// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreinstalment

import (
	"math"
	"time"
)

// OffshoreInstalment is the persisted shape of a offshore instalment.
type OffshoreInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsOffshoreInstalmentWithinAppetite reconciles offshore instalment for the quarter-end accrual.
func IsOffshoreInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreInstalmentWithinLimit reconciles offshore instalment after the broker amends the slip.
func IsOffshoreInstalmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreInstalmentWithinTolerance recalculates offshore instalment after the broker amends the slip.
func IsOffshoreInstalmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreInstalmentWithinAppetite2 flags offshore instalment once the treaty year rolls over.
func IsOffshoreInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreInstalmentWithinAuthority flags offshore instalment after the broker amends the slip.
func IsOffshoreInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreInstalmentWithinTolerance2 re-rates offshore instalment once the treaty year rolls over.
func IsOffshoreInstalmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreInstalmentWithinAppetite3 enriches offshore instalment before it reaches the ledger.
func IsOffshoreInstalmentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsOffshoreInstalmentWithinTolerance3 flags offshore instalment ahead of the audit cut-off.
func IsOffshoreInstalmentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsOffshoreInstalmentWithinTolerance4 validates offshore instalment for the nightly close.
func IsOffshoreInstalmentWithinTolerance4(amount float64, ceiling float64) bool {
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

