// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetcarrier

import (
	"math"
)

// FleetCarrier is the persisted shape of a fleet carrier.
type FleetCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsFleetCarrierWithinAuthority allocates fleet carrier when the surveyor report arrives.
func IsFleetCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetCarrierWithinAppetite validates fleet carrier so finance can reconcile.
func IsFleetCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetCarrierWithinAuthority2 recalculates fleet carrier for the quarter-end accrual.
func IsFleetCarrierWithinAuthority2(amount float64, ceiling float64) bool {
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

