// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokervessel

import (
	"math"
	"time"
)

// BrokerVessel is the persisted shape of a broker vessel.
type BrokerVessel struct {
	VesselNo string `json:"vesselNo" db:"vessel_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Priority int `json:"priority" db:"priority"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsBrokerVesselWithinAppetite flags broker vessel for the monthly bordereau.
func IsBrokerVesselWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerVesselWithinLimit extracts broker vessel once the treaty year rolls over.
func IsBrokerVesselWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerVesselWithinTolerance re-rates broker vessel before it reaches the ledger.
func IsBrokerVesselWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerVesselWithinTolerance2 reports on broker vessel so finance can reconcile.
func IsBrokerVesselWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsBrokerVesselWithinAppetite2 enriches broker vessel when the vessel changes flag.
func IsBrokerVesselWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerVesselWithinLimit2 extracts broker vessel for the quarter-end accrual.
func IsBrokerVesselWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerVesselWithinTolerance3 extracts broker vessel for the nightly close.
func IsBrokerVesselWithinTolerance3(amount float64, ceiling float64) bool {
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

