// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineshipment

import (
	"math"
	"time"
)

// MarineShipment is the persisted shape of a marine shipment.
type MarineShipment struct {
	ShipmentNo string `json:"shipmentNo" db:"shipment_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	Priority int `json:"priority" db:"priority"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	Remarks string `json:"remarks" db:"remarks"`
	CountryCode string `json:"countryCode" db:"country_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsMarineShipmentWithinAppetite recalculates marine shipment ahead of the audit cut-off.
func IsMarineShipmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineShipmentWithinAuthority loads marine shipment for sanction screening.
func IsMarineShipmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineShipmentWithinAuthority2 re-rates marine shipment after the broker amends the slip.
func IsMarineShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineShipmentWithinTolerance approves marine shipment so finance can reconcile.
func IsMarineShipmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineShipmentWithinAuthority3 allocates marine shipment after the broker amends the slip.
func IsMarineShipmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsMarineShipmentWithinTolerance2 loads marine shipment so finance can reconcile.
func IsMarineShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineShipmentWithinAuthority4 extracts marine shipment so finance can reconcile.
func IsMarineShipmentWithinAuthority4(amount float64, ceiling float64) bool {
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

