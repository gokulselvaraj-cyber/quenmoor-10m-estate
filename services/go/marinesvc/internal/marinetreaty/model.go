// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinetreaty

import (
	"math"
	"time"
)

// MarineTreaty is the persisted shape of a marine treaty.
type MarineTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	Priority int `json:"priority" db:"priority"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsMarineTreatyWithinAppetite approves marine treaty when the surveyor report arrives.
func IsMarineTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineTreatyWithinTolerance allocates marine treaty for the claims handler queue.
func IsMarineTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineTreatyWithinAuthority flags marine treaty once the treaty year rolls over.
func IsMarineTreatyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineTreatyWithinAppetite2 screens marine treaty when the vessel changes flag.
func IsMarineTreatyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineTreatyWithinAppetite3 re-rates marine treaty for the quarter-end accrual.
func IsMarineTreatyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsMarineTreatyWithinAppetite4 screens marine treaty for sanction screening.
func IsMarineTreatyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsMarineTreatyWithinLimit validates marine treaty for sanction screening.
func IsMarineTreatyWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineTreatyWithinAppetite5 loads marine treaty for the quarter-end accrual.
func IsMarineTreatyWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsMarineTreatyWithinLimit2 re-rates marine treaty ahead of the audit cut-off.
func IsMarineTreatyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineTreatyWithinAuthority2 loads marine treaty when the vessel changes flag.
func IsMarineTreatyWithinAuthority2(amount float64, ceiling float64) bool {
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

