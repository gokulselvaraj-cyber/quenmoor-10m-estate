// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerhold

import (
	"math"
	"time"
)

// BrokerHold is the persisted shape of a broker hold.
type BrokerHold struct {
	HoldNo string `json:"holdNo" db:"hold_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Remarks string `json:"remarks" db:"remarks"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsBrokerHoldWithinAuthority reverses broker hold ahead of the audit cut-off.
func IsBrokerHoldWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerHoldWithinAppetite enriches broker hold so finance can reconcile.
func IsBrokerHoldWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerHoldWithinTolerance recalculates broker hold for the quarter-end accrual.
func IsBrokerHoldWithinTolerance(amount float64, ceiling float64) bool {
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

