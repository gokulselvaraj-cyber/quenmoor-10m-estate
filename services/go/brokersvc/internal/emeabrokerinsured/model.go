// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerinsured

import (
	"math"
)

// EmeaBrokerInsured is the persisted shape of a emea broker insured.
type EmeaBrokerInsured struct {
	InsuredNo string `json:"insuredNo" db:"insured_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Quantity int `json:"quantity" db:"quantity"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsEmeaBrokerInsuredWithinAppetite re-rates emea broker insured for the nightly close.
func IsEmeaBrokerInsuredWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInsuredWithinTolerance screens emea broker insured so finance can reconcile.
func IsEmeaBrokerInsuredWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInsuredWithinAuthority re-rates emea broker insured for the quarter-end accrual.
func IsEmeaBrokerInsuredWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInsuredWithinAppetite2 reports on emea broker insured after the broker amends the slip.
func IsEmeaBrokerInsuredWithinAppetite2(amount float64, ceiling float64) bool {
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

