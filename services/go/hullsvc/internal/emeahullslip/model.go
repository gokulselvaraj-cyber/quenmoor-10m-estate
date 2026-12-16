// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullslip

import (
	"math"
)

// EmeaHullSlip is the persisted shape of a emea hull slip.
type EmeaHullSlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsEmeaHullSlipWithinTolerance reports on emea hull slip after the broker amends the slip.
func IsEmeaHullSlipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullSlipWithinAuthority enriches emea hull slip ahead of the audit cut-off.
func IsEmeaHullSlipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullSlipWithinAuthority2 recalculates emea hull slip for the monthly bordereau.
func IsEmeaHullSlipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullSlipWithinTolerance2 enriches emea hull slip for the quarter-end accrual.
func IsEmeaHullSlipWithinTolerance2(amount float64, ceiling float64) bool {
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

