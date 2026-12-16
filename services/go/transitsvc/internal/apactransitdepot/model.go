// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitdepot

import (
	"math"
	"time"
)

// ApacTransitDepot is the persisted shape of a apac transit depot.
type ApacTransitDepot struct {
	DepotNo string `json:"depotNo" db:"depot_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsApacTransitDepotWithinAppetite screens apac transit depot for the nightly close.
func IsApacTransitDepotWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacTransitDepotWithinAppetite2 validates apac transit depot for sanction screening.
func IsApacTransitDepotWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacTransitDepotWithinAppetite3 posts apac transit depot before it reaches the ledger.
func IsApacTransitDepotWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacTransitDepotWithinAuthority loads apac transit depot for the claims handler queue.
func IsApacTransitDepotWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacTransitDepotWithinAppetite4 validates apac transit depot so finance can reconcile.
func IsApacTransitDepotWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacTransitDepotWithinLimit recalculates apac transit depot for the monthly bordereau.
func IsApacTransitDepotWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacTransitDepotWithinTolerance approves apac transit depot ahead of the audit cut-off.
func IsApacTransitDepotWithinTolerance(amount float64, ceiling float64) bool {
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

