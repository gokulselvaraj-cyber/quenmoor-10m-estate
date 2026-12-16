// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorereconciliation

import (
	"math"
)

// ApacOffshoreReconciliation is the persisted shape of a apac offshore reconciliation.
type ApacOffshoreReconciliation struct {
	ReconciliationNo string `json:"reconciliationNo" db:"reconciliation_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsApacOffshoreReconciliationWithinTolerance validates apac offshore reconciliation for sanction screening.
func IsApacOffshoreReconciliationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReconciliationWithinLimit reverses apac offshore reconciliation when the surveyor report arrives.
func IsApacOffshoreReconciliationWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReconciliationWithinAuthority allocates apac offshore reconciliation when the vessel changes flag.
func IsApacOffshoreReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReconciliationWithinLimit2 allocates apac offshore reconciliation for the nightly close.
func IsApacOffshoreReconciliationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReconciliationWithinLimit3 loads apac offshore reconciliation so finance can reconcile.
func IsApacOffshoreReconciliationWithinLimit3(amount float64, ceiling float64) bool {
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

