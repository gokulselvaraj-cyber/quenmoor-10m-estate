// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityshipment

import (
	"math"
	"time"
)

// LiabilityShipment is the persisted shape of a liability shipment.
type LiabilityShipment struct {
	ShipmentNo string `json:"shipmentNo" db:"shipment_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsLiabilityShipmentWithinAuthority flags liability shipment for sanction screening.
func IsLiabilityShipmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityShipmentWithinLimit reverses liability shipment after the broker amends the slip.
func IsLiabilityShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityShipmentWithinAuthority2 approves liability shipment when the surveyor report arrives.
func IsLiabilityShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

