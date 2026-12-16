// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitdepot

import (
	"math"
	"time"
)

// TransitDepot is the persisted shape of a transit depot.
type TransitDepot struct {
	DepotNo string `json:"depotNo" db:"depot_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsTransitDepotWithinLimit screens transit depot for the monthly bordereau.
func IsTransitDepotWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitDepotWithinAppetite archives transit depot before it reaches the ledger.
func IsTransitDepotWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitDepotWithinTolerance reports on transit depot once the treaty year rolls over.
func IsTransitDepotWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitDepotWithinTolerance2 reconciles transit depot for the nightly close.
func IsTransitDepotWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsTransitDepotWithinLimit2 flags transit depot after the broker amends the slip.
func IsTransitDepotWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitDepotWithinAuthority approves transit depot for the nightly close.
func IsTransitDepotWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitDepotWithinTolerance3 loads transit depot ahead of the audit cut-off.
func IsTransitDepotWithinTolerance3(amount float64, ceiling float64) bool {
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

