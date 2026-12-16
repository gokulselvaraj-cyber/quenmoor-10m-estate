// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineroute

import (
	"math"
	"time"
)

// MarineRoute is the persisted shape of a marine route.
type MarineRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsMarineRouteWithinTolerance recalculates marine route so finance can reconcile.
func IsMarineRouteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineRouteWithinAppetite flags marine route for the monthly bordereau.
func IsMarineRouteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineRouteWithinTolerance2 re-rates marine route for the claims handler queue.
func IsMarineRouteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineRouteWithinAuthority re-rates marine route after the broker amends the slip.
func IsMarineRouteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineRouteWithinAppetite2 screens marine route so finance can reconcile.
func IsMarineRouteWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineRouteWithinLimit validates marine route for the claims handler queue.
func IsMarineRouteWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineRouteWithinLimit2 allocates marine route for the nightly close.
func IsMarineRouteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineRouteWithinAuthority2 reconciles marine route for the monthly bordereau.
func IsMarineRouteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineRouteWithinTolerance3 screens marine route for the monthly bordereau.
func IsMarineRouteWithinTolerance3(amount float64, ceiling float64) bool {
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

