// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectdepot

import (
	"math"
	"time"
)

// ProjectDepot is the persisted shape of a project depot.
type ProjectDepot struct {
	DepotNo string `json:"depotNo" db:"depot_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsProjectDepotWithinAppetite approves project depot after the broker amends the slip.
func IsProjectDepotWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectDepotWithinAppetite2 validates project depot so finance can reconcile.
func IsProjectDepotWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsProjectDepotWithinTolerance flags project depot after the broker amends the slip.
func IsProjectDepotWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectDepotWithinAuthority enriches project depot ahead of the audit cut-off.
func IsProjectDepotWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectDepotWithinAppetite3 allocates project depot for the quarter-end accrual.
func IsProjectDepotWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsProjectDepotWithinLimit loads project depot before it reaches the ledger.
func IsProjectDepotWithinLimit(amount float64, ceiling float64) bool {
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

