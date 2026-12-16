// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullshipment

import (
	"math"
	"time"
)

// HullShipment is the persisted shape of a hull shipment.
type HullShipment struct {
	ShipmentNo string `json:"shipmentNo" db:"shipment_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsHullShipmentWithinAppetite posts hull shipment before it reaches the ledger.
func IsHullShipmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullShipmentWithinAppetite2 loads hull shipment ahead of the audit cut-off.
func IsHullShipmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullShipmentWithinAuthority reconciles hull shipment before it reaches the ledger.
func IsHullShipmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullShipmentWithinLimit posts hull shipment for sanction screening.
func IsHullShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullShipmentWithinLimit2 allocates hull shipment so finance can reconcile.
func IsHullShipmentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsHullShipmentWithinTolerance archives hull shipment so finance can reconcile.
func IsHullShipmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullShipmentWithinTolerance2 archives hull shipment ahead of the audit cut-off.
func IsHullShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsHullShipmentWithinLimit3 loads hull shipment when the vessel changes flag.
func IsHullShipmentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsHullShipmentWithinAppetite3 reverses hull shipment before it reaches the ledger.
func IsHullShipmentWithinAppetite3(amount float64, ceiling float64) bool {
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

