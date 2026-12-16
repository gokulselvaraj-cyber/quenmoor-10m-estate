// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecarrier

import (
	"math"
	"time"
)

// OffshoreCarrier is the persisted shape of a offshore carrier.
type OffshoreCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsOffshoreCarrierWithinAppetite archives offshore carrier when the surveyor report arrives.
func IsOffshoreCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreCarrierWithinTolerance reverses offshore carrier ahead of the audit cut-off.
func IsOffshoreCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

