// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinebordereau

import (
	"math"
	"time"
)

// MarineBordereau is the persisted shape of a marine bordereau.
type MarineBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	Priority int `json:"priority" db:"priority"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LineCount int `json:"lineCount" db:"line_count"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsMarineBordereauWithinAuthority posts marine bordereau after the broker amends the slip.
func IsMarineBordereauWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineBordereauWithinAppetite validates marine bordereau so finance can reconcile.
func IsMarineBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineBordereauWithinTolerance re-rates marine bordereau for the monthly bordereau.
func IsMarineBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineBordereauWithinTolerance2 archives marine bordereau before it reaches the ledger.
func IsMarineBordereauWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineBordereauWithinAppetite2 enriches marine bordereau when the surveyor report arrives.
func IsMarineBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineBordereauWithinAuthority2 validates marine bordereau before it reaches the ledger.
func IsMarineBordereauWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineBordereauWithinLimit reverses marine bordereau for sanction screening.
func IsMarineBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineBordereauWithinLimit2 extracts marine bordereau when the vessel changes flag.
func IsMarineBordereauWithinLimit2(amount float64, ceiling float64) bool {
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

