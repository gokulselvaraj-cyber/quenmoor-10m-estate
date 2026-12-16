// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoredepot

import (
	"math"
	"time"
)

// OffshoreDepot is the persisted shape of a offshore depot.
type OffshoreDepot struct {
	DepotNo string `json:"depotNo" db:"depot_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Quantity int `json:"quantity" db:"quantity"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsOffshoreDepotWithinAppetite archives offshore depot for the monthly bordereau.
func IsOffshoreDepotWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreDepotWithinAppetite2 enriches offshore depot for the monthly bordereau.
func IsOffshoreDepotWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreDepotWithinTolerance validates offshore depot once the treaty year rolls over.
func IsOffshoreDepotWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreDepotWithinAuthority re-rates offshore depot when the vessel changes flag.
func IsOffshoreDepotWithinAuthority(amount float64, ceiling float64) bool {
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

